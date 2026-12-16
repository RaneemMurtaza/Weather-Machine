#pragma once                                  // include guard
#include "raylib.h"                           // Music type and the audio functions

// AmbientSound = ONE looping sound file that plays for a fixed number of seconds.
// It fades in during the first 2 seconds and fades out during the last 2 seconds,
// the same way the weather effects themselves fade in and out.
class AmbientSound {
private:
    Music music;                              // Raylib's streaming audio object (reads the file in small pieces while it plays)
    bool  loaded;                             // true if the file was found and opened
    float duration;                           // how long this sound plays in total (= the weather's lifetime)
    float remaining;                          // seconds left; 0 means "not playing"
    float maxVolume;                          // loudest it may get, 0.0 to 1.0

public:
    explicit AmbientSound(const char* path);  // loads the file (does NOT start it)
    ~AmbientSound();                          // stops and frees the audio

    AmbientSound(const AmbientSound&) = delete;              // one audio stream must have one owner, so copying is forbidden
    AmbientSound& operator=(const AmbientSound&) = delete;

    bool isPlaying() const;                   // still inside its time window?
    void start(float seconds, float volume);  // start looping for 'seconds' at up to 'volume'
    void update(float dt);                    // call every frame: keeps the stream fed, counts down, fades in/out
    void stop();                              // stop immediately
};