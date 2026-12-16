#include "WeatherAudio.h"                     // our own header
#include "../Weather/Wind.h"            // needed to ask a wind whether it is a Storm

WeatherAudio::WeatherAudio()
    : rain("Assets/Audio/rain_drizzle.wav"),          // each AmbientSound loads its file here
      breeze("Assets/Audio/wind_breeze.wav"),
      storm("Assets/Audio/wind_storm.wav"),
      leaves("Assets/Audio/leaves_rustle.wav"),
      snow("Assets/Audio/snow_hush.wav"),
      fog("Assets/Audio/fog_ambience.wav") {}

bool WeatherAudio::isPlaying(const WeatherEffect& effect) const {
    switch (effect.getType()) {                       // which kind of weather is it?
        case WeatherType::Rain: return rain.isPlaying();
        case WeatherType::Snow: return snow.isPlaying();
        case WeatherType::Fog:  return fog.isPlaying();
        case WeatherType::Wind: return breeze.isPlaying() || storm.isPlaying();   // breeze and storm count as the same weather: only one wind at a time
        default:                return false;         // lightning has no looping sound here, so a new strike is always allowed
    }
}

void WeatherAudio::start(const WeatherEffect& effect) {
    float seconds = effect.getTimeLeft();             // a brand-new effect's time left = its full lifetime, so the sound lasts exactly as long as the weather

    switch (effect.getType()) {
        case WeatherType::Rain:
            rain.start(seconds, 0.7f);                // (lifetime, max volume)
            break;
        case WeatherType::Snow:
            snow.start(seconds, 0.6f);
            break;
        case WeatherType::Fog:
            fog.start(seconds, 0.6f);
            break;
        case WeatherType::Wind: {
            const WindEffect& wind = static_cast<const WindEffect&>(effect);   // safe: getType() just told us it is a WindEffect
            if (wind.isStorm()) {
                storm.start(seconds, 0.9f);           // strong wind, loud
                leaves.start(seconds, 0.8f);          // and heavy rustling
            } else {
                breeze.start(seconds, 0.6f);          // gentle wind
                leaves.start(seconds, 0.45f);         // and soft rustling
            }
            break;
        }
        default:
            break;                                    // lightning: thunder is played inside LightningEffect itself
    }
}

void WeatherAudio::update(float dt) {
    rain.update(dt);                          // every sound keeps streaming, counts down and fades
    breeze.update(dt);
    storm.update(dt);
    leaves.update(dt);
    snow.update(dt);
    fog.update(dt);
}

void WeatherAudio::stopAll() {
    rain.stop();
    breeze.stop();
    storm.stop();
    leaves.stop();
    snow.stop();
    fog.stop();
}