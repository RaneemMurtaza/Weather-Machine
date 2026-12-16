#include "raylib.h"                           // Raylib: window, input, drawing, audio
#include <memory>                             // std::unique_ptr, std::make_unique

#include "Core(timers)/WolrdManager.h"                // the boss that owns the clock, weather and landscape
#include "Core(timers)/WeatherAudio.h"                // the ambient sounds
#include "UI/ControlPanel.h"                  // the buttons along the bottom

#include "Weather/RainEffect.h"               // every weather we can create from a button click
#include "Weather/SnowEffect.h"
#include "Weather/Fog.h"
#include "Weather/Lightning.h"
#include "Weather/Wind.h"

#include "World/House.h"                      // every landscape object we place at the start
#include "World/Tree.h"
#include "World/Pond.h"

// Turns a button click into the right weather and its sound. It lives here (not in ControlPanel) so the UI stays
// separate from the weather classes: the panel only reports WHAT was clicked, main decides what happens.
static void applyAction(WorldManager& world, WeatherAudio& audio, PanelAction action,
                        int w, int h, float groundY) {
    if (action == PanelAction::None) return;                 // nothing was clicked this frame

    if (action == PanelAction::Clear) {
        world.clearWeather();                                // remove all weather...
        audio.stopAll();                                     // ...and silence the sounds
        return;
    }

    std::unique_ptr<WeatherEffect> effect;                   // a base pointer: it can hold ANY weather (polymorphism)
    switch (action) {
        case PanelAction::Rain:      effect = std::make_unique<RainEffect>(w, h, groundY); break;
        case PanelAction::Snow:      effect = std::make_unique<SnowEffect>(w, h, groundY); break;
        case PanelAction::Fog:       effect = std::make_unique<FogEffect>(w, h, groundY); break;
        case PanelAction::Lightning: effect = std::make_unique<LightningEffect>(w, h, groundY); break;
        case PanelAction::Breeze:    effect = std::make_unique<WindEffect>(w, h, groundY, WindMode::Breeze); break;
        case PanelAction::Storm:     effect = std::make_unique<WindEffect>(w, h, groundY, WindMode::Storm); break;
        default: break;
    }
    if (!effect) return;

    if (audio.isPlaying(*effect)) return;                    // that weather is already running: ignore the click (no stacked duplicates)

    audio.start(*effect);                                    // start its sound for exactly as long as the weather lasts
    world.addWeather(std::move(effect));                     // hand the effect over to the world (it owns it from now on)
}

int main() {
    const int   screenWidth  = 1000;          // window size in pixels
    const int   screenHeight = 650;
    const float groundY      = screenHeight * 0.68f;   // where the grass starts (the sky is everything above)

    InitWindow(screenWidth, screenHeight, "Weather Machine");   // open the window
    InitAudioDevice();                        // start the sound system (must happen before any sound is loaded)
    SetTargetFPS(60);                         // aim for 60 frames per second (movement uses dt, so speed doesn't depend on this)

    {   // inner scope: everything declared inside is destroyed at the closing brace, BEFORE the audio device is closed
        WorldManager world(screenWidth, screenHeight, groundY);   // the clock, the weather list and the landscape list
        ControlPanel panel(screenWidth, screenHeight);            // the buttons
        WeatherAudio audio;                                       // all the ambient sounds

        // Place the landscape. House and Tree positions are their bottom-centre; Pond's is the centre of the water.
        // A bigger y puts an object lower on screen, which makes it look closer. They are added back to front.
        world.addObject(std::make_unique<Tree>(Vector2{  290.0f, groundY + 10.0f }));
        world.addObject(std::make_unique<House>(Vector2{ 500.0f, groundY + 20.0f }));
        world.addObject(std::make_unique<Tree>(Vector2{  150.0f, groundY + 25.0f }));
        world.addObject(std::make_unique<Tree>(Vector2{  900.0f, groundY + 25.0f }));
        world.addObject(std::make_unique<Pond>(Vector2{  730.0f, groundY + 90.0f }));

        while (!WindowShouldClose()) {        // runs once per frame until the window is closed
            float dt = GetFrameTime();        // seconds the last frame took (for frame-rate independent movement)
            if (dt > 0.1f) dt = 0.1f;         // if the window was dragged or the PC stalled, don't let the simulation jump ahead

            PanelAction action = panel.update();                                   // 1. read the mouse
            applyAction(world, audio, action, screenWidth, screenHeight, groundY); // 2. start or stop weather (and its sound)
            Vector2 mouse = GetMousePosition();
        if (action == PanelAction::None &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
            mouse.y < panel.getTop()) {
            auto strike = std::make_unique<LightningEffect>(screenWidth, screenHeight, groundY, mouse.x);
            audio.start(*strike);
            world.addWeather(std::move(strike));
        }
        
            audio.update(dt);                                                      // 3. keep the sounds streaming and fading
            world.update(dt);                                                      // 4. advance the clock, weather and landscape

            BeginDrawing();                   // everything drawn until EndDrawing() forms one frame

            world.draw();                     // sky, stars, ground, landscape, night shade, weather, clock (back to front)
            panel.draw();                     // buttons on top

            DrawRectangle(screenWidth - 250, 10, 240, 58, Fade(BLACK, 0.4f));   // info box (top right) showing the static counters
            DrawText(TextFormat("Active weather: %d", WeatherEffect::getLiveCount()), screenWidth - 240, 16, 18, WHITE);
            DrawText(TextFormat("Lightning strikes: %d", LightningEffect::getTotalStrikes()), screenWidth - 240, 40, 18, WHITE);
            DrawText(TextFormat("Intensity: %.2f", world.getWeatherIntensity()), screenWidth - 240, 64, 18, WHITE);
            EndDrawing();                     // show the finished frame
        }
    }   // world, panel and audio are destroyed here, while the audio device is still open

    CloseAudioDevice();                       // shut the sound system down
    CloseWindow();                            // close the window
    return 0;                                 // program finished normally
}