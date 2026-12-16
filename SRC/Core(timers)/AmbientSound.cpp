#include "AmbientSound.h"                     // our own header

AmbientSound::AmbientSound(const char* path)
    : music(),                                // start with an empty Music (all zeros)
      loaded(false),                          // nothing loaded yet
      duration(0.0f),
      remaining(0.0f),                        // not playing
      maxVolume(0.0f) {

    music = LoadMusicStream(path);            // Raylib: open the audio file (path is relative to where the program is started)
    loaded = music.frameCount > 0;            // a missing file leaves frameCount at 0, and every function below then just skips the sound
    if (loaded) {
        music.looping = true;                 // repeat the file until we stop it
    }
}

AmbientSound::~AmbientSound() {
    if (loaded) {
        StopMusicStream(music);               // stop playback first
        UnloadMusicStream(music);             // then free the memory
    }
}

bool AmbientSound::isPlaying() const {
    return remaining > 0.0f;                  // playing while there is time left
}

void AmbientSound::start(float seconds, float volume) {
    duration = seconds;                       // remember how long to play
    remaining = seconds;                      // the countdown starts now
    maxVolume = volume;                       // remember the loudest allowed volume
    if (loaded) {
        SetMusicVolume(music, 0.0f);          // start silent; update() fades it in
        PlayMusicStream(music);               // begin playback
    }
}

void AmbientSound::update(float dt) {
    if (remaining <= 0.0f) return;            // not playing: nothing to do

    if (loaded) {
        UpdateMusicStream(music);             // Raylib needs this every frame to keep streaming the file (otherwise it stutters)
    }

    remaining -= dt;                          // count down with the SAME dt the weather uses, so sound and weather end together
    float elapsed = duration - remaining;     // seconds played so far
    float fadeIn  = elapsed / 2.0f;           // rises 0 -> 1 over the first 2 seconds
    float fadeOut = remaining / 2.0f;         // falls 1 -> 0 over the last 2 seconds
    float fade = fadeIn < fadeOut ? fadeIn : fadeOut;   // use whichever is smaller
    if (fade < 0.0f) fade = 0.0f;             // keep the fade inside 0..1
    if (fade > 1.0f) fade = 1.0f;

    if (loaded) {
        SetMusicVolume(music, maxVolume * fade);        // apply the volume
    }

    if (remaining <= 0.0f) {                  // time is up
        remaining = 0.0f;
        if (loaded) {
            StopMusicStream(music);           // stop completely
        }
    }
}

void AmbientSound::stop() {
    remaining = 0.0f;                         // mark as not playing
    if (loaded) {
        StopMusicStream(music);               // and silence it (used by the Clear button)
    }
}