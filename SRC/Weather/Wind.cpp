#include "Wind.h"                       // our own header
#include <cmath>                              

// Streak (one line of moving air)

WindEffect::Streak::Streak(Vector2 pos, float spd, float len)
    : position(pos), speed(spd), length(len) {}     // store the three values

void WindEffect::Streak::move(float dt) {
    position.x += speed * dt;                 // slide right
}

bool WindEffect::Streak::hasLeft(int screenWidth) const {
    return position.x > screenWidth;          //  passed the right edge of screen, so the whole streak is gone
}

void WindEffect::Streak::respawn(float groundY) {
    position.x = -length;                     // just outside the left edge
    position.y = (float)GetRandomValue(0, (int)groundY);   //random height bw the sky and the ground
}

void WindEffect::Streak::draw(Color color) const {
    DrawLineEx(position, Vector2{ position.x + length, position.y }, 2.0f, color); // horizontal line, 2 px thick
}

// WindEffect

WindEffect::WindEffect(int screenW, int screenH, float groundLevelY, WindMode windMode)
    : WeatherEffect(screenW, screenH, groundLevelY, randomDuration(),
                    windMode == WindMode::Storm ? 1.0f : 0.35f),   //if Storm,then full strength otherwise Breeze (35% strength)
      mode(windMode) {                                             // remember which mode

    int count        = (mode == WindMode::Storm) ? 70 : 30;        // storm has more no of  streaks
    int minSpeed     = (mode == WindMode::Storm) ? 900 : 300;      // 900 for storm and 300 for breeze
    int maxSpeed     = (mode == WindMode::Storm) ? 1400 : 500;    //1400 for storm and 500 for breeze
    
for (int i = 0; i < count; i++) {
        Vector2 pos = { (float)GetRandomValue(-100, screenWidth),
                        (float)GetRandomValue(0, (int)groundY) };  // scattered across the sky
        float spd = (float)GetRandomValue(minSpeed, maxSpeed);     // speed depends on the mode
        float len = (float)GetRandomValue(40, 100);                // random length
        streaks.push_back(Streak(pos, spd, len));                  // make a Streak, then put it in the list
    }
}

void WindEffect::update(float dt) {
    WeatherEffect::update(dt);                // parent handles the timer

    for (auto& streak : streaks) {
        streak.move(dt);                      // move every streak
        if (streak.hasLeft(screenWidth)) {
            streak.respawn(groundY);          // reappear from the left side
        }
    }
}

void WindEffect::draw()
// draw  wind streaks for the current frame
{
    Color color = Fade(WHITE, 0.25f * getFade());   // make it white (25%)
    for (const auto& streak : streaks)
    // loop over each streak by read-only reference without copying
    {
        streak.draw(color);                   // each streak draws itself
    }
}

WeatherType WindEffect::getType() const {
    return WeatherType::Wind;                 // returns Wind
}

WindMode WindEffect::getMode() const {
    return mode;                              // getter
}

bool WindEffect::isStorm() const {
    return mode == WindMode::Storm;           // true only in Storm mode
}

float WindEffect::getStrength() const {
    float gust = 0.85f + 0.15f * sinf(elapsed * 2.0f);  // (sine) wave so wind looks like real gusts
    return intensity * gust * getFade();               
    // multiply so each factor scales the strength proportionally, and 0 fade turns wind completely off
}