#include "Tree.h"                            // our own header
#include <cmath>                              
#include "../weather/Wind.h"            // for getStrength() and isStorm()
#include "../weather/Lightning.h"       // for getStrikePosition() and getScorchAlpha()

// LeafCluster (one clump of leaves)
    //offsetFromBase=distance in pixels from the bottom of the tree's trunk to the center of a specific leaf cluster
    //swayFactor=How much of the wind sway this leaf clump gets (1.0 = full, 0.0 = none)
   
    

Tree::LeafCluster::LeafCluster(Vector2 offsetFromBase, float r, Color leafColor, float sway)
    : offset(offsetFromBase), radius(r), color(leafColor), swayFactor(sway) {}  // store the four values
    

void Tree::LeafCluster::draw(Vector2 treeBase, float swayOffset, float snowCover, float scorch) const {
    Vector2 c = { treeBase.x + offset.x + swayOffset * swayFactor,   // base + offset + sideways push from the wind
                  treeBase.y + offset.y };
    DrawCircleV(c, radius, color);                                   // the green clump

    if (snowCover > 0.01f) {
        DrawCircleV(Vector2{ c.x, c.y - radius * 0.25f }, radius * 0.75f,
                    Fade(WHITE, 0.9f * snowCover));                  // white snowy top with a green rim below when snow hits
    }
    if (scorch > 0.01f) {
        DrawCircleV(c, radius, Fade(BLACK, 0.65f * scorch));         // black color on tree when lightning hits
    }
}

//Branch (can fall off in a storm)

Tree::Branch::Branch(Vector2 centerPoint, float len, float ang)
    : homeCenter(centerPoint), homeAngle(ang), length(len),
      center(centerPoint), angle(ang),                               // starts attached, so current = home
      velocity{ 0.0f, 0.0f }, spin(0.0f),
      state(State::Attached), restTimer(0.0f), opacity(1.0f),
      armed(false), dropAt(0.0f) {}

void Tree::Branch::arm(bool willFall) {
    armed = willFall;                                                // does this branch fall in this storm?
    dropAt = (float)GetRandomValue(2, 9);                            // and after how many seconds of storm
}

bool Tree::Branch::isDue(float stormTime) const {
    return armed && state == State::Attached && stormTime >= dropAt; // only an attached, armed branch whose time has come
}

void Tree::Branch::detach() {
    state = State::Falling;                                          // it breaks off
    armed = false;                                                   // won't fall again until the next storm arms it
    velocity = { (float)GetRandomValue(-60, 60), 0.0f };             // small random sideways push, no starting downward speed
    spin = (float)GetRandomValue(-400, 400) / 100.0f;                // random rotation speed (radians per second)
}

void Tree::Branch::update(float dt, float landY) {
    if (state == State::Attached) {
        opacity += dt;                                               // fade in after regrowing...
        if (opacity > 1.0f) opacity = 1.0f;                          // ...up to fully visible
    }
    else if (state == State::Falling) {
        velocity.y += 700.0f * dt;                                   // gravity
        center.x += velocity.x * dt;                                 // move sideways
        center.y += velocity.y * dt;                                 // move down
        angle += spin * dt;                                          // tumble while falling
        if (center.y >= landY - 4.0f) {                              // reached the ground?
            center.y = landY - 4.0f;                                 // rest on top of it
            state = State::Resting;
            restTimer = 0.0f;
        }
    }
    else {                                                           // Resting on the ground
        restTimer += dt;
        if (restTimer > 5.0f) {                                      // after 5 seconds...
            opacity = 1.0f - (restTimer - 5.0f);                     // ...fade out over 1 second
            if (opacity < 0.0f) opacity = 0.0f;
        }
        if (restTimer >= 6.0f) {                                     // then it grows back on the tree
            center = homeCenter;
            angle = homeAngle;
            velocity = { 0.0f, 0.0f };
            state = State::Attached;
            opacity = 0.0f;                                          // and fades in (handled in the Attached branch above)
        }
    }
}

void Tree::Branch::draw(float swayOffset) const {
    if (opacity <= 0.01f) return;                                    // invisible: nothing to draw

    float sway = (state == State::Attached) ? swayOffset * 0.5f : 0.0f;   // attached branches move with the wind, fallen ones don't
    Vector2 dir = { cosf(angle), sinf(angle) };                      // unit vector pointing along the branch
    Vector2 mid = { center.x + sway, center.y };                     // middle of the branch
    Vector2 root = { mid.x - dir.x * length / 2.0f, mid.y - dir.y * length / 2.0f };   // end touching the trunk
    Vector2 tip  = { mid.x + dir.x * length / 2.0f, mid.y + dir.y * length / 2.0f };   // outer end

    DrawLineEx(root, tip, 6.0f, Fade(Color{ 101, 67, 33, 255 }, opacity));   // brown wood
    DrawCircleV(tip, 11.0f, Fade(Color{ 40, 150, 50, 255 }, opacity));      // green leaf tuft on the tip
}

//  Tree 

Tree::Tree(Vector2 basePosition)
    : WorldObject(basePosition),              // parent first (stores the position)
      windStrength(0.0f), windTarget(0.0f), swayPhase(0.0f), swayOffset(0.0f),
      snowCover(0.0f), scorch(0.0f), stormTimer(0.0f),
      snowing(false), struck(false), stormNow(false), stormRunning(false) {

    // Four overlapping clumps make the crown. Offsets are relative to the base of the trunk (negative y = up).
    clusters.emplace_back(Vector2{   0.0f, -150.0f }, 40.0f, Color{ 34, 139, 34, 255 }, 1.0f);   // top clump: moves the most
    clusters.emplace_back(Vector2{ -38.0f, -115.0f }, 36.0f, Color{ 46, 150, 50, 255 }, 0.8f);   // left clump
    clusters.emplace_back(Vector2{  38.0f, -115.0f }, 36.0f, Color{ 46, 150, 50, 255 }, 0.8f);   // right clump
    clusters.emplace_back(Vector2{   0.0f, -110.0f }, 42.0f, Color{ 30, 125, 35, 255 }, 0.7f);   // middle clump: moves the least

    // Three branches growing out of the trunk. A small helper works out each branch's middle point from where it
    // starts on the trunk (rootHeight above the ground), how long it is, and which way it points.
    auto addBranch = [this](float rootHeight, float length, float angle) {
        Vector2 root = { position.x, position.y - rootHeight };                 // where the branch touches the trunk
        Vector2 mid  = { root.x + cosf(angle) * length / 2.0f,                  // half a branch-length along its direction
                         root.y + sinf(angle) * length / 2.0f };
        branches.emplace_back(mid, length, angle);                              // create the Branch inside the vector
    };
    addBranch(40.0f, 55.0f, 3.64f);           // low branch, points up-left   (angle in radians: 3.14 = left, a bit more = slightly up)
    addBranch(55.0f, 50.0f, -0.5f);           // middle branch, points up-right (-0.5 = right and slightly up)
    addBranch(68.0f, 45.0f, 3.84f);           // higher branch, points up-left, steeper
}

void Tree::reactTo(const WeatherEffect& effect) {
    switch (effect.getType()) {               // getType() tells us exactly which child class this is...
        case WeatherType::Wind: {
            const WindEffect& wind = static_cast<const WindEffect&>(effect);   // ...so the cast is safe
            float s = wind.getStrength();
            if (s > windTarget) windTarget = s;                // use the strongest wind running
            if (wind.isStorm()) stormNow = true;               // remember that a storm is active
            break;
        }
        case WeatherType::Snow:
            snowing = true;
            break;
        case WeatherType::Lightning: {
            const LightningEffect& bolt = static_cast<const LightningEffect&>(effect);
            if (fabsf(bolt.getStrikePosition().x - position.x) < 80.0f) {   // did it land close to this tree?
                struck = true;
                scorch = bolt.getScorchAlpha();                // copy the strike's fade so tree and ground mark fade together
            }
            break;
        }
        default:
            break;                            // rain and fog don't change the tree
    }
}

void Tree::update(float dt) {
    WorldObject::update(dt);                  // parent advances the clock

    // --- wind sway ---
    windStrength = approach(windStrength, windTarget, 1.5f, dt);       // ease towards the requested wind, so sway never jumps
    float freq = 1.5f + windStrength * 6.0f;                           // stronger wind = faster swinging
    swayPhase += freq * dt;                                            // add to the angle (adding, not multiplying time, avoids jumps when freq changes)
    swayOffset = sinf(swayPhase) * windStrength * 14.0f                // main sway: up to 14 pixels in a storm
               + sinf(time * 0.8f) * 1.5f;                             // tiny constant movement so the tree is never completely frozen

    // --- storm: branches fall ---
    if (stormNow) {
        if (!stormRunning) {                                           // a new storm just started
            stormRunning = true;
            stormTimer = 0.0f;
            for (size_t i = 0; i < branches.size(); i++) {
                branches[i].arm(i < 2 || GetRandomValue(0, 1) == 1);   // the first two always fall, the third falls half of the time (so 2 or 3 branches)
            }
        }
        stormTimer += dt;
        for (auto& branch : branches) {
            if (branch.isDue(stormTimer)) {
                branch.detach();                                       // time to break off
            }
        }
    } else {
        stormRunning = false;                                          // storm over, ready for the next one
    }

    // --- snow and lightning scorch ---
    snowCover = approach(snowCover, snowing ? 1.0f : 0.0f, snowing ? 0.12f : 0.25f, dt);
    if (!struck) {
        scorch = approach(scorch, 0.0f, 2.0f, dt);                     // no strike this frame: scorch fades away
    }

    for (auto& branch : branches) {
        branch.update(dt, position.y);                                 // each branch handles its own falling and regrowing
    }

    windTarget = 0.0f;                        // reset: reactTo() sets these again this frame if the weather is still running
    snowing = false;
    struck = false;
    stormNow = false;
}

void Tree::draw() {
    DrawRectangle((int)(position.x - 12), (int)(position.y - 100), 24, 100, Color{ 101, 67, 33, 255 });  // trunk
    if (scorch > 0.01f) {
        DrawRectangle((int)(position.x - 12), (int)(position.y - 100), 24, 100, Fade(BLACK, 0.5f * scorch)); // darkened trunk after a strike
    }

    for (const auto& cluster : clusters) {
        cluster.draw(position, swayOffset, snowCover, scorch);         // each clump draws itself (with snow and scorch)
    }

    for (const auto& branch : branches) {
        branch.draw(swayOffset);                                       // branches on top, so falling ones stay visible
    }
}
