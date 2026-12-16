#include "Pond.h"                            // our own header
#include <algorithm>                          // std::remove_if, to delete finished ripples
#include <cmath>                              // sinf, cosf, sqrtf

// ---------- Ripple (one expanding ring) ----------

Pond::Ripple::Ripple(Vector2 centerPoint, float lifeTime, float maxR)
    : center(centerPoint), age(0.0f), life(lifeTime), maxRadius(maxR) {}   // new ripple has age 0

void Pond::Ripple::update(float dt) {
    age += dt;                                // time passes
}

bool Pond::Ripple::isDone() const {
    return age >= life;                       // used by the pond to delete it
}

void Pond::Ripple::draw() const {
    float t = age / life;                     // 0 at birth, 1 at the end
    float r = maxRadius * t;                  // the ring grows as it ages
    float alpha = (1.0f - t) * 0.8f;          // and fades out
    DrawEllipseLines((int)center.x, (int)center.y, r, r * 0.35f, Fade(WHITE, alpha)); // flattened ring (height is 35% of width) to match the pond's perspective
}

// ---------- Pond ----------

Pond::Pond(Vector2 centre, float halfWidth, float halfHeight)
    : WorldObject(centre),                    // parent first (stores the position)
      radiusX(halfWidth),
      radiusY(halfHeight),
      snowCover(0.0f),
      rippleTimer(0.0f),
      raining(false),
      snowing(false),
      rainIntensity(0.0f) {}

void Pond::reactTo(const WeatherEffect& effect) {
    switch (effect.getType()) {
        case WeatherType::Rain:
            raining = true;
            rainIntensity = effect.getIntensity();   // heavier rain = more ripples
            break;
        case WeatherType::Snow:
            snowing = true;
            break;
        default:
            break;                            // other weather doesn't affect the pond
    }
}

void Pond::spawnRipple() {
    float angle = (float)GetRandomValue(0, 628) / 100.0f;           // random direction (0 to about 2*pi)
    float dist  = sqrtf((float)GetRandomValue(0, 100) / 100.0f) * 0.8f; // sqrt spreads ripples evenly instead of bunching them in the middle; 0.8 keeps them inside the edge
    Vector2 c = { position.x + cosf(angle) * radiusX * dist,        // point inside the oval
                  position.y + sinf(angle) * radiusY * dist };
    ripples.emplace_back(c, 1.2f, (float)GetRandomValue(14, 24));   // lives 1.2 s, grows to a random size
}

void Pond::update(float dt) {
    WorldObject::update(dt);                  // parent advances the clock

    snowCover = approach(snowCover, snowing ? 1.0f : 0.0f, snowing ? 0.12f : 0.25f, dt);  // snow layer fades in slowly, melts faster

    if (raining && ripples.size() < MAX_RIPPLES) {
        rippleTimer += dt;
        float interval = 0.12f / (rainIntensity > 0.1f ? rainIntensity : 0.1f);   // heavier rain = shorter wait
        if (rippleTimer >= interval) {
            rippleTimer = 0.0f;
            spawnRipple();
        }
    }

    for (auto& ripple : ripples) {
        ripple.update(dt);                    // age every ripple
    }
    ripples.erase(                            // remove the finished ones
        std::remove_if(ripples.begin(), ripples.end(),
            [](const Ripple& r) { return r.isDone(); }),
        ripples.end());

    raining = false;                          // reset: reactTo() sets them again if the weather is still running
    snowing = false;
}

void Pond::draw() {
    int cx = (int)position.x;                 // centre of the pond
    int cy = (int)position.y;

    DrawEllipse(cx, cy, radiusX + 6.0f, radiusY + 4.0f, Color{ 110, 85, 60, 255 });  // muddy rim (slightly bigger oval behind the water)
    DrawEllipse(cx, cy, radiusX, radiusY, Color{ 70, 140, 210, 255 });               // the water

    float shimmer = 0.5f + 0.5f * sinf(time * 1.5f);                                 // slowly pulses between 0 and 1
    DrawEllipse(cx - (int)(radiusX * 0.2f), cy - (int)(radiusY * 0.2f),
                radiusX * 0.45f, radiusY * 0.3f, Fade(WHITE, 0.08f + 0.06f * shimmer)); // soft light patch that gives the water a little life

    for (const auto& ripple : ripples) {
        ripple.draw();                        // each ripple draws itself
    }

    if (snowCover > 0.01f) {
        DrawEllipse(cx, cy, radiusX * 0.95f, radiusY * 0.9f,
                    Fade(Color{ 235, 245, 255, 255 }, 0.9f * snowCover));            // white layer on top of the water, slightly smaller so a thin blue edge shows
    }
}