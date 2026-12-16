#include "WeatherEffect.h"                    // our own header

int WeatherEffect::liveCount = 0;             // a static member must be defined once in a .cpp; starts at 0

WeatherEffect::WeatherEffect(int screenW, int screenH, float groundLevelY,
                             float durationSeconds, float startIntensity)
    : screenWidth(screenW),                   // store window width
      screenHeight(screenH),                  // store window height
      groundY(groundLevelY),                  // store ground position
      intensity(0.0f),                        // just  a placeholder... the real value is set below through the setter
      duration(durationSeconds > 0.1f ? durationSeconds : 0.1f), // never allow a zero or negative lifetime
      elapsed(0.0f),                          // just started, so 0 seconds have passed
      active(true) {                          // starts running immediately
    setIntensity(startIntensity);             // reuse the setter so the value is always clamped to 0..1(keep it in valid range)
    liveCount++;                              // one more weather object exists
}

WeatherEffect::~WeatherEffect() {
    liveCount--;                              // one less weather object exists
}

void WeatherEffect::update(float dt) {
    elapsed += dt;                            // time passes (dt = seconds since last frame, so it is frame-rate independent i.e speed stays the same on fast or slow PCs)
    if (elapsed >= duration) {                // has the weather used up its time?
        elapsed = duration;                   // stop exactly at the end
        active = false;                       // WorldManager will see isFinished() and remove it
    }
}

float WeatherEffect::getFade() const {
    float fadeIn  = elapsed / FADE_TIME;              //gradually turns the weather ON at the start (0 to 1)
    float fadeOut = (duration - elapsed) / FADE_TIME; // gradually turns the weather OFF at the end (1 to 0)
    float fade = fadeIn < fadeOut ? fadeIn : fadeOut; // use whichever is smaller
    if (fade < 0.0f) fade = 0.0f;                     // nvrr let it go below 0% (compleetly invisible)
    if (fade > 1.0f) fade = 1.0f;                     // never let it go above 100% (full strength)
    return fade;                                      //send back the final brightness/strength (0 to 1)
}

float WeatherEffect::randomDuration() {
    return (float)GetRandomValue(15, 20);     // a whole number of seconds from 15 to 20
}

bool WeatherEffect::isFinished() const { return !active; }   // finished = not active

bool WeatherEffect::isActive() const { return active; }      // simple getter

float WeatherEffect::getIntensity() const { return intensity; } // simple getter

void WeatherEffect::setIntensity(float value) {
    if (value < 0.0f) value = 0.0f;           // encapsulation: bad values are corrected here...
    if (value > 1.0f) value = 1.0f;           // ...so intensity can never leave the range 0..1
    intensity = value;                        // store the safe value
}
void WeatherEffect::adjustIntensity(float delta) {// loop through all active weather effects
    setIntensity(intensity + delta);           //reuse setIntensity so the result stays clamped between 0 and 1
    }


float WeatherEffect::getTimeLeft() const {
    return duration - elapsed;                // seconds remaining
}

int WeatherEffect::getLiveCount() {
    return liveCount;                         // static function: no object needed, just reads the shared counter
}