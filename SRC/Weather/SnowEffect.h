#pragma once                                  // include guard
#include <vector>                             // to store all snowflakes
#include "WeatherEffect.h"                    // the parent class

// SnowEffect IS-A WeatherEffect
class SnowEffect : public WeatherEffect {
private:

    // One single snowflake. It knows how to drift, land, respawn and draw itself.
    class Flake {
    private:
        Vector2 position;                     // current position
        float   fallSpeed;                    // slow fall speed, pixels per second
        float   radius;                       // size of the flake
        float   swayAmount;                   // how far it wobbles left and right
        float   phase;                        // random starting point of the wobble so flakes don't sway in sync
    public:
        Flake(Vector2 pos, float speed, float r, float sway, float startPhase);   // constructor
        void fall(float dt, float time);      // move down and sway sideways
        bool hasLanded(float groundY) const;  // reached the ground?
        void respawn(int screenWidth);        // back to the top
        void draw(Color color) const;         // draw the flake as a small circle
    };

    static constexpr int MAX_FLAKES = 250;    // number of flakes at full intensity

    std::vector<Flake> flakes;                // composition: the snow HAS flakes

    int activeFlakeCount() const;             // how many flakes are in use right now (grows as snow fades in)

public:
    explicit SnowEffect(int screenW, int screenH, float groundLevelY, float startIntensity = 1.0f);

    void update(float dt) override;
    void draw() override;
    WeatherType getType() const override;     // returns WeatherType::Snow
};