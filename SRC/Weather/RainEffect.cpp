#include "RainEffect.h"                       // our own header

// ---------- Drop (one raindrop) ----------

RainEffect::Drop::Drop(Vector2 pos, float spd, float len)
    : position(pos), speed(spd), length(len) {}      // just store the three values

void RainEffect::Drop::fall(float dt, float slant) {
    position.y += speed * dt;                 // fall down: pixels per second x seconds = pixels this frame
    position.x += slant * dt;                 // drift sideways a little
}

bool RainEffect::Drop::hasLanded(float groundY) const {
    return position.y >= groundY;             // true once the drop reaches the ground line
}

void RainEffect::Drop::respawn(int screenWidth) {
    position.x = (float)GetRandomValue(-50, screenWidth);    // new random x (starts a bit left because the rain drifts right)
    position.y = -length - (float)GetRandomValue(0, 100);    // start just above the top, at a random extra height so drops don't arrive in rows
}

void RainEffect::Drop::draw(float slant, Color color) const {
    Vector2 tail = { position.x - slant * length / speed,    // the streak trails behind the drop, in the direction it came from
                     position.y - length };
    DrawLineV(tail, position, color);         // Raylib: draw a line from tail to the drop's position
}

// ---------- RainEffect ----------

RainEffect::RainEffect(int screenW, int screenH, float groundLevelY, float startIntensity)
    : WeatherEffect(screenW, screenH, groundLevelY, randomDuration(), startIntensity) { // build the parent part first (15-20 s lifetime)

    for (int i = 0; i < MAX_DROPS; i++) {                    // create all drops up front
        Vector2 pos = { (float)GetRandomValue(-50, screenWidth),
                        (float)GetRandomValue(0, (int)groundY) };   // spread over the whole sky so rain looks full from the first frame
        float spd = (float)GetRandomValue(500, 800);         // each drop has its own speed
        float len = (float)GetRandomValue(10, 20);           // and its own length
        drops.emplace_back(pos, spd, len);                   // build the Drop directly inside the vector
    }
}

int RainEffect::activeDropCount() const {
    return (int)(drops.size() * intensity * getFade());      // more intensity and more fade = more drops (so rain starts and ends gently)
}

void RainEffect::update(float dt) {
    WeatherEffect::update(dt);                // let the parent handle the 15-20 s timer

    int count = activeDropCount();            // how many drops to move this frame
    for (int i = 0; i < count; i++) {
        drops[i].fall(dt, SLANT);             // move it
        if (drops[i].hasLanded(groundY)) {    // reached the ground?
            drops[i].respawn(screenWidth);    // send it back to the top (drops are recycled, never deleted)
        }
    }
}

void RainEffect::draw() {
    Color color = Fade(Color{ 170, 200, 255, 255 }, 0.7f);  // light blue, 70% visible
    int count = activeDropCount();
    for (int i = 0; i < count; i++) {
        drops[i].draw(SLANT, color);          // each drop draws itself
    }
}

WeatherType RainEffect::getType() const {
    return WeatherType::Rain;                 // other classes (House, Pond) use this to recognise rain
}