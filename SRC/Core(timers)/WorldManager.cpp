#include "WolrdManager.h"                      // our own header
#include <algorithm>                           // std::remove_if, used to delete finished weather

WorldManager::WorldManager(int width, int height, float groundLevelY)
    : screenWidth(width),                      // store the window width
      screenHeight(height),                    // store the window height
      groundY(groundLevelY),                   // store where the ground begins
      timeCycle(300.0f) {                      // 300 seconds = a 5 minute day (members are built in declaration order)

    for (int i = 0; i < 80; i++) {             // make 80 stars
        float x = (float)GetRandomValue(0, screenWidth);              
        // raylib func selecting value bw 0 and screenwdth,conversion into float and giving the random width to the star

        float y = (float)GetRandomValue(0, (int)(groundY * 0.8f));    // random height, kept well above the ground
        stars.push_back(Vector2{ x, y });                             
         // Instantiate a Vector2 type object and store it in 'stars' using push_back() (so the star positions persist)
    }
}

float WorldManager::getWeatherIntensity() const {
    if (weatherEffects.empty()) {               // no weather running right now
        return 0.0f;                            // show 0.00 when nothing is active
    }
    
    return weatherEffects.front()->getIntensity();   // return the first active weather's intensity
}

void WorldManager::addWeather(std::unique_ptr<WeatherEffect> effect) {
    weatherEffects.push_back(std::move(effect));  
     // unique_ptr can't be copied, so WeatherEffect's object's
     // ownership(which is in unique_ptr) is moved(without copying) from effect to  weatherEffects vector 
     // to keep the WeatherEffect object alive after the addWeather() function ends
}

void WorldManager::addObject(std::unique_ptr<WorldObject> object) {
    worldObjects.push_back(std::move(object));     
    //  // unique_ptr can't be copied, so WorldObject's object's
    // ownership(which is in unique_ptr) is moved(without copying) from object to worldObjects vector
    // to keep the WorldObject alive after the addObject() function ends
}

void WorldManager::clearWeather() {
    weatherEffects.clear();                        // destroys every effect (unique_ptr deletes them automatically)
}

void WorldManager::update(float dt) {
    timeCycle.update(dt);                          // move the day/night clock forward

    for (auto& effect : weatherEffects) {          // go through every active weather...
        effect->update(dt);                        // POLYMORPHISM: Rain, Snow, Fog each run their own update()
    }

    weatherEffects.erase(                          // remove weather that has run 
        std::remove_if(weatherEffects.begin(), weatherEffects.end(),
        // if a weather is done ie isfinished is true,it skips it and if false it places it in slot 0,then the next unfinished weather in 1
            [](const std::unique_ptr<WeatherEffect>& e) { return e->isFinished(); }), 
            // quick unnamed mini-function: takes one effect (e) and checks if it's done
        weatherEffects.end());                   

    for (auto& object : worldObjects) {            // now the landscape
        object->update(dt);                        // each object animates itself
        for (const auto& effect : weatherEffects) {// the bridge between the two hierarchies:
            object->reactTo(*effect);              // tell the object about each running weather (polymorphic call)
        }
    }
}//object is pointer to a worldobject

void WorldManager::draw() {
    drawSky();                                     // layer 1 (back): sky color
    drawStars();                                   // layer 2: stars (invisible in daytime)
    drawGround();                                  // layer 3: grass

    for (auto& object : worldObjects) {            // layer 4: house, trees, pond
        object->draw();                            // POLYMORPHISM: each draws itself
    }

    drawNightOverlay();                            // layer 5: darkens everything above at night

    for (auto& effect : weatherEffects) {          // layer 6 (front): weather falls in front of the scene
        effect->draw();                            // POLYMORPHISM again
    }

    drawClock();                                   // layer 7: UI text on top of everything
}

void WorldManager::drawSky() {
    ClearBackground(timeCycle.getSkyColor());      // paint the whole window with the current sky color
}

void WorldManager::drawStars() {
    float alpha = (timeCycle.getDarkness() - 0.2f) / 0.35f; // at 0.2 darkness,alpha=0,0.35 is how much darkness needs to rise after 0.2 for alpha to hit 1.0
    if (alpha <= 0.0f) return;                     // daytime: nothing to draw
    if (alpha > 1.0f) alpha = 1.0f;                // never more than fully visible

    for (const Vector2& star : stars) {            // each saved star position
        DrawCircleV(star, 1.5f, Fade(WHITE, alpha)); // small white dot, see-through according to alpha
    }
}

void WorldManager::drawGround() {
    DrawRectangle(0, (int)groundY,                 // start at the left edge, at the ground height
                  screenWidth,                     // full window width
                  screenHeight - (int)groundY,     // down to the bottom of the window
                  Color{ 60, 140, 60, 255 });      // grass green
}

void WorldManager::drawNightOverlay() {
    DrawRectangle(0, 0, screenWidth, screenHeight, // cover the whole window
                  Fade(Color{ 0, 0, 30, 255 }, timeCycle.getDarkness())); // dark blue, strength = current darkness
}

void WorldManager::drawClock() {
    int totalMinutes = (int)(timeCycle.getHour() * 60.0f);  // convert hours to whole minutes
    DrawRectangle(10, 10, 90, 34, Fade(BLACK, 0.4f));       // dark box so the text is readable on any sky color
    DrawText(TextFormat("%02d:%02d", totalMinutes / 60, totalMinutes % 60), // "%02d" pads to 2 digits, e.g. 06:05
             20, 17, 24, WHITE);                            // x, y, font size, color
}

float WorldManager::getGroundY() const {
    return groundY;                                // simple getter
}

const TimeCycle& WorldManager::getTimeCycle() const {
    return timeCycle;                              // returns a read-only reference (no copy)
}
