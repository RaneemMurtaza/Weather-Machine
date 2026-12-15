#pragma once                                  // include guard
#include <vector>                             // to store the fog clouds
#include "WeatherEffect.h"                    // the parent class
#include "raylib.h"

// FogEffect IS-A WeatherEffect. Fog looks the same every time it is triggered.
class FogEffect : public WeatherEffect {
private:


    // One slowly drifting patch of fog (a big soft oval).
    class FogBank {
    private:
        Vector2 position;                     // centre of the oval since center is in the from of (x,y) so type is vector2
        float   radiusX;                      // half width
        float   radiusY;                      // half height
        float   speed;                        // drift speed in pixels per second
    public:
        FogBank(Vector2 pos, float rx, float ry, float spd);      // constructor
        void drift(float dt, int screenWidth);                    // move right, wrap around when it leaves the screen
        void draw(Color color) const;                             // draw the oval
    };

    static constexpr int BANK_COUNT = 8;      //BANK=a patch of fog,constexpr means 8 is compile time constant

    std::vector<FogBank> banks;               // composition: the fog HAS banks

public:
    explicit FogEffect(int screenW, int screenH, float groundLevelY, float startIntensity = 1.0f);

    void update(float dt) override;
    void draw() override;
    WeatherType getType() const override;     // returns WeatherType::Fog
};
