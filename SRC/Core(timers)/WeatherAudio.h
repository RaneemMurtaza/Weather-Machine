#pragma once                                  // include guard
#include "AmbientSound.h"                     // the single-sound class (composition: we HAVE six of them)
#include "../weather/WeatherEffect.h"         // so we can ask a weather what type it is and how long it lasts

// WeatherAudio = owns all the ambient sounds and decides which weather plays which file.
// (thunder.wav is NOT handled here: LightningEffect already plays it by itself.)
class WeatherAudio {
private:
    AmbientSound rain;                        // rain_drizzle.wav
    AmbientSound breeze;                      // wind_breeze.wav  (gentle wind)
    AmbientSound storm;                       // wind_storm.wav   (strong wind)
    AmbientSound leaves;                      // leaves_rustle.wav, plays together with breeze AND storm
    AmbientSound snow;                        // snow_hush.wav
    AmbientSound fog;                         // fog_ambience.wav

public:
    WeatherAudio();                           // loads all six files

    bool isPlaying(const WeatherEffect& effect) const;   // is the sound of this kind of weather already playing?
    void start(const WeatherEffect& effect);             // start the right sound(s) for exactly as long as this weather lasts
    void update(float dt);                               // call once per frame
    void stopAll();                                      // silence everything (Clear button)
};