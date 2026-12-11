#include "TimeCycle.h"               // our own header (the class declaration)
#include <cmath>                     // fmodf() for wrapping values around

TimeCycle::TimeCycle(float dayLengthSeconds)
    : elapsed(0.0f),                                          // the day starts at 0 seconds
      dayLength(dayLengthSeconds > 1.0f ? dayLengthSeconds : 1.0f) { // protect against 0 or negative lengths (would divide by zero later)

    // Build the day as checkpoints. emplace_back creates each Keyframe directly inside the vector.
    keyframes.emplace_back(0.00f, Color{ 135, 206, 235, 255 }, 0.00f);  // bright sunny morning (start of the program)
    keyframes.emplace_back(0.30f, Color{ 165, 150, 225, 255 }, 0.00f);  // purplish noon
    keyframes.emplace_back(0.55f, Color{ 255, 140,  60, 255 }, 0.10f);  // orange sunset
    keyframes.emplace_back(0.70f, Color{  70,  50, 110, 255 }, 0.30f);  // dusk, going dark
    keyframes.emplace_back(0.80f, Color{  10,  15,  45, 255 }, 0.55f);  // night begins
    keyframes.emplace_back(0.92f, Color{  10,  15,  45, 255 }, 0.55f);  // deep night (stays dark until here)
    keyframes.emplace_back(1.00f, Color{ 135, 206, 235, 255 }, 0.00f);  // dawn, same as the first one so the loop has no jump
}

void TimeCycle::update(float dt) {
    elapsed += dt;                                            // add the time the last frame took (this is the frame-rate independence)
    if (elapsed >= dayLength) {                               // did we pass the end of the day?
        elapsed = fmodf(elapsed, dayLength);                  // wrap back to the start, keeping any leftover time
    }
}

float TimeCycle::getProgress() const {
    return elapsed / dayLength;                               // e.g. 150 s of 300 s = 0.5 (halfway through the day)
}

float TimeCycle::getHour() const {
    return fmodf(6.0f + getProgress() * 24.0f, 24.0f);        // day starts at 06:00 (morning); wraps past 24 back to 0
}

int TimeCycle::findSegment(float progress) const {
    for (int i = 0; i < (int)keyframes.size() - 1; i++) {    // look at each pair of neighbouring keyframes
        if (progress <= keyframes[i + 1].getTime()) {         // are we before the END of this pair?
            return i;                                         // yes, so we are inside this pair
        }
    }
    return (int)keyframes.size() - 2;                         // safety fallback: use the last pair
}

float TimeCycle::segmentT(int i, float progress) const {
    const Keyframe& a = keyframes[i];                         // keyframe we just passed
    const Keyframe& b = keyframes[i + 1];                     // keyframe we are heading to
    float t = (progress - a.getTime()) / (b.getTime() - a.getTime()); // plain 0..1 position between them
    return t * t * (3.0f - 2.0f * t);                         // "smoothstep": starts and ends gently, so changes feel cinematic
}

unsigned char TimeCycle::lerpByte(unsigned char a, unsigned char b, float t) {
    return (unsigned char)(a + (b - a) * t);                  // a at t=0, b at t=1, in-between values otherwise
}

Color TimeCycle::getSkyColor() const {
    float p = getProgress();                                  // where are we in the day
    int i = findSegment(p);                                   // which two keyframes surround us
    float t = segmentT(i, p);                                 // how far between them
    Color a = keyframes[i].getSky();                          // earlier keyframe's color
    Color b = keyframes[i + 1].getSky();                      // later keyframe's color
    return Color{ lerpByte(a.r, b.r, t),                      // blend red
                  lerpByte(a.g, b.g, t),                      // blend green
                  lerpByte(a.b, b.b, t),                      // blend blue
                  255 };                                      // fully opaque
}

float TimeCycle::getDarkness() const {
    float p = getProgress();                                  // same steps as the sky color
    int i = findSegment(p);
    float t = segmentT(i, p);
    float a = keyframes[i].getDarkness();                     // darkness at the earlier keyframe
    float b = keyframes[i + 1].getDarkness();                 // darkness at the later keyframe
    return a + (b - a) * t;                                   // blend the number the same way
}
