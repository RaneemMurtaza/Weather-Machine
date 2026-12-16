#pragma once                                  // include guard
#include <vector>                             // to store the points of the zig-zag bolt
#include "WeatherEffect.h"                    // the parent class

// LightningEffect IS-A WeatherEffect.
// One click = one strike: a quick flash, thunder, and a black scorch mark on the ground for 5 seconds.
class LightningEffect : public WeatherEffect {
private:
    static constexpr float FLASH_TIME  = 0.4f;   // how long the bright flash and bolt last (seconds)
    static constexpr float SCORCH_TIME = 5.0f;   // how long the black mark(scorch) stays (seconds)

    static int   totalStrikes;                // static: counts every strike since the program started
    static float lastStrikeX;                 // static: remembers where the previous strike landed, so the next one lands elsewhere

    Vector2              strikePoint;         // where the bolt hits the ground
    std::vector<Vector2> bolt;                // the points from the sky down to strikePoint
    Sound                thunder;             // Raylib sound object, loaded from the audio file
    bool                 soundLoaded;         // true if the sound file was found

    void buildBolt();                         // creates the zig-zag shape (private helper)

public:
    LightningEffect(int screenW, int screenH, float groundLevelY);
    LightningEffect(int screenW, int screenH, float groundLevelY, float targetX);

    ~LightningEffect() override;              // frees the sound when the effect is deleted

    void update(float dt) override;
    void draw() override;
    WeatherType getType() const override;     // returns WeatherType::Lightning

    Vector2 getStrikePosition() const;        // lets a Tree check "was I hit?"
    float   getScorchAlpha() const;           // 1.0 = scorch fully black, fades to 0 at the end

    static int getTotalStrikes();             // read the static counter
};