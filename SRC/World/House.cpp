#include "House.h"                           // our own header
#include <algorithm>                          // std::remove_if, to delete drips that landed

// ---------- Drip (one water drop from the roof) ----------

House::Drip::Drip(Vector2 startPosition)
    : position(startPosition), speed(0.0f) {}  // starts at the roof edge, not moving yet

void House::Drip::fall(float dt) {
    speed += 500.0f * dt;                     // gravity: speed grows every frame
    position.y += speed * dt;                 // move down by speed x time
}

bool House::Drip::hasLanded(float groundY) const {
    return position.y >= groundY;             // true at the ground line
}

void House::Drip::draw() const {
    DrawCircleV(position, 2.0f, Fade(Color{ 150, 190, 255, 255 }, 0.9f));  // small light-blue dot
}

// ---------- House ----------

House::House(Vector2 basePosition)
    : WorldObject(basePosition),              // build the parent part first (stores the position)
      wetness(0.0f),                          // starts dry
      snowCover(0.0f),                        // starts with no snow
      dripTimer(0.0f),
      raining(false),
      snowing(false) {}

void House::reactTo(const WeatherEffect& effect) {
    switch (effect.getType()) {               // ask the weather what kind it is
        case WeatherType::Rain:
            raining = true;                   // just remember it; update() does the real work
            break;
        case WeatherType::Snow:
            snowing = true;
            break;
        default:
            break;                            // fog, wind and lightning don't change the house
    }
}

void House::spawnDrip() {
    bool  left = GetRandomValue(0, 1) == 0;                          // pick the left or the right roof edge
    float edge = ROOF_HALF_WIDTH - (float)GetRandomValue(0, 10);     // slightly random spot along the edge
    float x = position.x + (left ? -edge : edge);                    // roof edge sticks out past the wall, so drips fall beside it
    float y = position.y - WALL_HEIGHT;                              // the roof starts at the top of the walls
    drips.emplace_back(Vector2{ x, y });                             // create the drip inside the vector
}

void House::update(float dt) {
    WorldObject::update(dt);                  // parent advances the clock

    // Smoothly move towards "wet/snowy" while the weather is on and back to "dry/clear" when it is off.
    wetness   = approach(wetness,   raining ? 1.0f : 0.0f, raining ? 1.0f  : 0.4f,  dt);   // wet in 1 s, dries in 2.5 s
    snowCover = approach(snowCover, snowing ? 1.0f : 0.0f, snowing ? 0.12f : 0.25f, dt);   // builds in about 8 s, melts in 4 s

    if (wetness > 0.15f) {                    // roof is wet enough to drip (it keeps dripping a little after the rain stops)
        dripTimer += dt;
        float interval = 0.25f / wetness;     // wetter roof = more frequent drips
        if (dripTimer >= interval) {
            dripTimer = 0.0f;
            spawnDrip();
        }
    }

    for (auto& drip : drips) {
        drip.fall(dt);                        // every drip falls
    }
    drips.erase(                              // delete the drips that reached the ground
        std::remove_if(drips.begin(), drips.end(),
            [this](const Drip& d) { return d.hasLanded(position.y); }),
        drips.end());

    raining = false;                          // reset: reactTo() will set these again this frame if the weather is still running
    snowing = false;
}

void House::draw() {
    float x = position.x;                     // short names to keep the shapes readable
    float y = position.y;

    DrawRectangle((int)(x + 35), (int)(y - 175), 20, 50, Color{ 120, 70, 60, 255 });   // chimney (drawn first, the roof covers its base)

    DrawRectangle((int)(x - WALL_WIDTH / 2), (int)(y - WALL_HEIGHT),
                  (int)WALL_WIDTH, (int)WALL_HEIGHT, Color{ 190, 140, 95, 255 });      // walls

    DrawRectangle((int)(x - 15), (int)(y - 55), 30, 55, Color{ 100, 60, 35, 255 });    // door

    DrawRectangle((int)(x - 60), (int)(y - 80), 32, 30, Color{ 190, 225, 245, 255 });  // left window
    DrawRectangleLines((int)(x - 60), (int)(y - 80), 32, 30, Color{ 90, 60, 40, 255 });// its frame
    DrawRectangle((int)(x + 28), (int)(y - 80), 32, 30, Color{ 190, 225, 245, 255 });  // right window
    DrawRectangleLines((int)(x + 28), (int)(y - 80), 32, 30, Color{ 90, 60, 40, 255 });// its frame

    Vector2 tip   = { x, y - WALL_HEIGHT - ROOF_HEIGHT };             // top point of the roof
    Vector2 left  = { x - ROOF_HALF_WIDTH, y - WALL_HEIGHT };         // bottom-left corner of the roof
    Vector2 right = { x + ROOF_HALF_WIDTH, y - WALL_HEIGHT };         // bottom-right corner of the roof
    DrawTriangle(tip, left, right, Color{ 170, 50, 45, 255 });        // roof (Raylib wants the corners in this order: top, left, right)

    float c = snowCover * 0.85f;              // how much of the roof the snow covers (never the whole roof, so the red edge stays visible)
    if (c > 0.01f) {
        Vector2 snowLeft  = { x - ROOF_HALF_WIDTH * c, tip.y + ROOF_HEIGHT * c };  // a smaller copy of the roof triangle...
        Vector2 snowRight = { x + ROOF_HALF_WIDTH * c, tip.y + ROOF_HEIGHT * c };  // ...anchored at the same tip, so it grows downwards
        DrawTriangle(tip, snowLeft, snowRight, Fade(WHITE, 0.95f));                // white snow cap
    }

    for (const auto& drip : drips) {
        drip.draw();                          // each drip draws itself
    }
}