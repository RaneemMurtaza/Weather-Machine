#pragma once                                  // include guard
#include <vector>                             // to store the ripples
#include "WorldObject.h"                      // the parent class

// Pond IS-A WorldObject.
// Rain: ripples spread across the water. Snow: a white layer covers the surface (and melts away afterwards).
class Pond : public WorldObject {
private:

    // One expanding ring on the water surface.
    class Ripple {
    private:
        Vector2 center;                       // where the ring started
        float   age;                          // seconds since it appeared
        float   life;                         // total seconds it lives
        float   maxRadius;                    // size it reaches at the end of its life
    public:
        Ripple(Vector2 centerPoint, float lifeTime, float maxR);  // constructor
        void update(float dt);                // age the ripple
        bool isDone() const;                  // true when it has lived its full life
        void draw() const;                    // draw a growing, fading oval outline
    };

    static constexpr size_t MAX_RIPPLES = 40; // never keep more than this many rings alive

    float radiusX;                            // half the pond width
    float radiusY;                            // half the pond height (smaller, so it looks flat like a pond seen from the side)
    float snowCover;                          // 0 = clear water, 1 = fully covered with snow
    float rippleTimer;                        // counts time until the next ripple
    bool  raining;                            // set by reactTo, used and cleared by update
    bool  snowing;
    float rainIntensity;                      // how hard it rains (controls how often ripples appear)

    std::vector<Ripple> ripples;              // composition: the pond HAS ripples

    void spawnRipple();                       // creates one ripple at a random spot on the water

public:
    Pond(Vector2 centre, float halfWidth = 100.0f, float halfHeight = 28.0f);  // centre of the water oval and its size

    void update(float dt) override;
    void draw() override;
    void reactTo(const WeatherEffect& effect) override;
};