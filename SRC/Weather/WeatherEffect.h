#pragma once                                  // include guard
#include "raylib.h"                           // brings in Raylib types like Color and Vector2

// The five kinds of weather used in our project
//Defines a scoped enum named WeatherType with five allowed options(so code only uses vlaid weather names (compiler catchess typos))
enum class WeatherType { Rain, Snow, Fog, Lightning, Wind };

// WeatherEffect = the abstract base class of every weather.
class WeatherEffect {
private:
    static int liveCount;                     // static member:ONE counter shared by all weather objects (how many weather objs exist right now)

protected:                                    // protected = visible to this class and derived classes, hidden from everyone else
    int   screenWidth;                        // window width 
    int   screenHeight;                       // window height
    float groundY;                            // y where the ground starts (rain/snow stop here)
    float intensity;                          // strength of the weather, 0.0 to 1.0
    float duration;                           // how many seconds this weather lasts in total
    float elapsed;                            // seconds this weather has been running
    bool  active;                             // true while running, false once it has finished

    static constexpr float FADE_TIME = 2.0f;  // takes 2 seconds to smoothly fade in at teh start and fade out at teh end

    float getFade() const;                    // 0 to 1: rises at the start, falls at the end (so weather never pops in or out)
    static float randomDuration();            // picks a random duration between 15 and 20 seconds

public:
    WeatherEffect(int screenW, int screenH, float groundLevelY,
                  float durationSeconds, float startIntensity);   // constructor
    virtual ~WeatherEffect();                 // VIRTUAL destructor

    WeatherEffect(const WeatherEffect&) = delete;              // weather objects can't be copied...
    WeatherEffect& operator=(const WeatherEffect&) = delete;   // ...only moved around by pointer (also protects Lightning's sound)

    // The three polymorphic functions: each derived class MUST implement
    virtual void update(float dt) = 0;        // move/animate the weather (it also has a body in the .cpp that derived classes reuse for the timer)
    virtual void draw() = 0;                  // paint the weather
    virtual WeatherType getType() const = 0;  // tell the world which weather this is

    bool  isFinished() const;                 // true once the weather has run its full time
    bool  isActive() const;                   // opposite of isFinished
    float getIntensity() const;               // read the strength
    void  setIntensity(float value);          // change the strength (value is clamped to 0..1)
    void  adjustIntensity(float delta);       // step strength up/down by delta (clamped to 0..1)
    float getTimeLeft() const;                // seconds remaining

    static int getLiveCount();                // how many weather objects exist right now
};