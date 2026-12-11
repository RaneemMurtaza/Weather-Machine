#pragma once                         // include guard: this header is only pasted into a file once
#include <vector>                    // std::vector, to store the list of keyframes
#include "raylib.h"                  // needed because we use Raylib's Color type

// TimeCycle = the clock of the world.
// It counts seconds and turns them into: time of day, sky color, and night darkness.
class TimeCycle {
private:

    // Keyframe = one "checkpoint" of the day (for example: sunset, with an orange sky).
    // It is a class nested INSIDE TimeCycle and private, so only TimeCycle can use it.
    class Keyframe {
    private:
        float time;                  // position in the day, 0.0 to 1.0
        Color sky;                   // sky color at that moment
        float darkness;              // night-overlay strength at that moment

    public:
        Keyframe(float t, Color c, float d)             // constructor: sets all three values when the object is created
            : time(t), sky(c), darkness(d) {}

        float getTime() const     { return time; }      // getter: read-only access to the time
        Color getSky() const      { return sky; }       // getter: read-only access to the sky color
        float getDarkness() const { return darkness; }  // getter: read-only access to the darkness
    };

    float elapsed;                   // seconds passed in the current day (0 up to dayLength)
    float dayLength;                 // real seconds for one full 24-hour day (300 = 5 minutes)
    std::vector<Keyframe> keyframes; // the whole day described as checkpoints, filled in the constructor

    int   findSegment(float progress) const;                  // which two keyframes are we between? (returns the first one's index)
    float segmentT(int i, float progress) const;              // how far between keyframe i and i+1, with smooth easing (0 to 1)
    static unsigned char lerpByte(unsigned char a, unsigned char b, float t); // blend one color channel; static = needs no object data

public:
    explicit TimeCycle(float dayLengthSeconds = 300.0f);      // constructor; default is 5 minutes. 'explicit' stops accidental float -> TimeCycle conversions

    void  update(float dt);          // advance the clock by dt seconds (dt = time of the last frame)

    float getProgress() const;       // how far through the day we are: 0.0 = start, 1.0 = end
    float getHour() const;           // the in-world hour for display, 0.0 to 24.0
    Color getSkyColor() const;       // the sky color for the current moment (smoothly blended)
    float getDarkness() const;       // 0.0 = full daylight, up to about 0.55 = deep night
};
