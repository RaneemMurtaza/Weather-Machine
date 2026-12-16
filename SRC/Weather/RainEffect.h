#pragma once                                  // include guard
#include <vector>                             // to store all raindrops
#include "WeatherEffect.h"                    // the base class

// RainEffect IS-A WeatherEffect (public inheritance)
class RainEffect : public WeatherEffect {
private:

    // One single raindrop. It is a small private class that knows how to move and draw itself.
    class Drop {
    private:
        Vector2 position;                     // where the drop is right now
        float   speed;                        // fall speed in pixels per second
        float   length;                       // length of the drawn streak in pixels
    public:
        Drop(Vector2 pos, float spd, float len);                  // constructor
        void fall(float dt, float slant);                         // move the drop for this frame
        bool hasLanded(float groundY) const;                      // did it reach the ground?
        void respawn(int screenWidth);                            // put it back above the top of the screen
        void draw(float slant, Color color) const;                // draw the streak
    };

    static constexpr int   MAX_DROPS = 300;   // how many drops exist at full intensity
    static constexpr float SLANT     = 40.0f; // sideways drift in pixels per second (rain falls slightly slanted)

    std::vector<Drop> drops;                  // composition: the rain HAS drops

    int activeDropCount() const;              // how many drops are in use right now (grows as the rain fades in)

public:
    explicit RainEffect(int screenW, int screenH, float groundLevelY, float startIntensity = 1.0f);

    void update(float dt) override;           // override = replaces the parent's pure virtual function
    void draw() override;
    WeatherType getType() const override;     // returns WeatherType::Rain
};