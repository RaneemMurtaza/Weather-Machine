#pragma once                                  // include guard
#include <vector>                            
#include "WeatherEffect.h"                    // the parent class

// The two wind modes the user can pick from the control panel
enum class WindMode { Breeze, Storm };

// WindEffect IS-A WeatherEffect.

class WindEffect : public WeatherEffect {
private:

    // One white streak of moving air.
    class Streak {
    private:
        Vector2 position;                     // left end (tail) of the streak
        float   speed;                        // pixels per second, always moving right
        float   length;                       // streak length in pixels
    public:
        Streak(Vector2 pos, float spd, float len);                // constructor
        void move(float dt);                                      // advance to the right
        bool hasLeft(int screenWidth) const;                      // gone past the right edge ie the screen boundary
        void respawn(float groundY);                              // re-enter from the left edge at a new height
        void draw(Color color) const;                             // draw it as a horizontal line
    };

    WindMode            mode;                 // Breeze or Storm
    std::vector<Streak> streaks;              // composition: the wind HAS streaks

public:
    WindEffect(int screenW, int screenH, float groundLevelY, WindMode windMode = WindMode::Breeze);

    void update(float dt) override;
    void draw() override;
    WeatherType getType() const override;     // returns WeatherType

    WindMode getMode() const;                 // which mode of wind is this
    bool     isStorm() const;                 //  check for Tree ie should branches fall?
    float    getStrength() const;             // current wind strength 0..1
};