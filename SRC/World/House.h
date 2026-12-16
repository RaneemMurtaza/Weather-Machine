#pragma once                                  // include guard
#include <vector>                             // to store the roof drips
#include "WorldObject.h"                      // the parent class

// House IS-A WorldObject.
// Rain: water drips from the roof edges. Snow: a white cap builds up on the roof.
class House : public WorldObject {
private:

    // One water drip falling from the roof edge. It speeds up as it falls (gravity).
    class Drip {
    private:
        Vector2 position;                     // where the drip is
        float   speed;                        // current fall speed, grows every frame
    public:
        explicit Drip(Vector2 startPosition); // constructor
        void fall(float dt);                  // accelerate and move down
        bool hasLanded(float groundY) const;  // reached the ground?
        void draw() const;                    // draw as a tiny blue circle
    };

    static constexpr float WALL_WIDTH      = 150.0f;   // wall rectangle width
    static constexpr float WALL_HEIGHT     = 100.0f;   // wall rectangle height
    static constexpr float ROOF_HEIGHT     = 70.0f;    // height of the roof triangle
    static constexpr float ROOF_HALF_WIDTH = 90.0f;    // half the roof width (the roof sticks out past the walls)

    float wetness;                            // 0 = dry roof, 1 = soaked (drives the dripping)
    float snowCover;                          // 0 = no snow, 1 = full snow cap
    float dripTimer;                          // counts time until the next drip is created
    bool  raining;                            // set by reactTo, used and cleared by update
    bool  snowing;                            // same idea for snow

    std::vector<Drip> drips;                  // composition: the house HAS drips

    void spawnDrip();                         // creates one drip at a roof edge

public:
    explicit House(Vector2 basePosition);     // basePosition = bottom-centre of the house, on the ground

    void update(float dt) override;
    void draw() override;
    void reactTo(const WeatherEffect& effect) override;
};