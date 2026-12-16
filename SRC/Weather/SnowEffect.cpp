#include "SnowEffect.h"                       // our own header
#include <cmath>                              // sinf() for the swaying motion

// ---------- Flake (one snowflake) ----------

SnowEffect::Flake::Flake(Vector2 pos, float speed, float r, float sway, float startPhase)
    : position(pos), fallSpeed(speed), radius(r), swayAmount(sway), phase(startPhase) {} // store all five values

void SnowEffect::Flake::fall(float dt, float time) {
    position.y += fallSpeed * dt;                                     // drift down slowly
    position.x += sinf(time * 1.5f + phase) * swayAmount * dt;        // sin() swings between -1 and 1, so the flake sways left and right
}

bool SnowEffect::Flake::hasLanded(float groundY) const {
    return position.y >= groundY;             // true at the ground line
}

void SnowEffect::Flake::respawn(int screenWidth) {
    position.x = (float)GetRandomValue(0, screenWidth);              // random x
    position.y = -radius - (float)GetRandomValue(0, 100);            // just above the screen, with a random extra height
}

void SnowEffect::Flake::draw(Color color) const {
    DrawCircleV(position, radius, color);     // Raylib: filled circle at the flake position
}

// ---------- SnowEffect ----------

SnowEffect::SnowEffect(int screenW, int screenH, float groundLevelY, float startIntensity)
    : WeatherEffect(screenW, screenH, groundLevelY, randomDuration(), startIntensity) { // parent first (15-20 s lifetime)

    for (int i = 0; i < MAX_FLAKES; i++) {                           // create all flakes up front
        Vector2 pos = { (float)GetRandomValue(0, screenWidth),
                        (float)GetRandomValue(0, (int)groundY) };    // spread over the sky so snow looks full immediately
        float speed = (float)GetRandomValue(40, 90);                 // slow fall
        float r     = (float)GetRandomValue(2, 4);                   // small flakes
        float sway  = (float)GetRandomValue(20, 40);                 // sideways wobble strength
        float phase = (float)GetRandomValue(0, 628) / 100.0f;        // random angle from 0 to about 2*pi
        flakes.emplace_back(pos, speed, r, sway, phase);             // build the Flake inside the vector
    }
}

int SnowEffect::activeFlakeCount() const {
    return (int)(flakes.size() * intensity * getFade());             // scales with intensity and with the fade in/out
}

void SnowEffect::update(float dt) {
    WeatherEffect::update(dt);                // parent handles the timer

    int count = activeFlakeCount();
    for (int i = 0; i < count; i++) {
        flakes[i].fall(dt, elapsed);          // 'elapsed' (protected, from the parent) drives the sway
        if (flakes[i].hasLanded(groundY)) {
            flakes[i].respawn(screenWidth);   // recycle the flake
        }
    }
}

void SnowEffect::draw() {
    Color color = Fade(WHITE, 0.9f);          // almost fully white
    int count = activeFlakeCount();
    for (int i = 0; i < count; i++) {
        flakes[i].draw(color);                // each flake draws itself
    }
}

WeatherType SnowEffect::getType() const {
    return WeatherType::Snow;                 // House, Pond and Tree use this to add their snow cover
}