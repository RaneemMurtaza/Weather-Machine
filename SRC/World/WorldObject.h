#pragma once                                  // include guard
#include "raylib.h"                           // Vector2 and other Raylib types
#include "../weather/WeatherEffect.h"         // needed because reactTo() receives a WeatherEffect

// WorldObject = the abstract base class (blueprint) of everything that stands in the landscape

class WorldObject {
protected:                                    // visible to this class and its derived classes (House, Tree, Pond)
    Vector2 position;                         // where the object stands (House/Tree: bottom-centre on the ground, Pond: centre)
    float   time;                             // seconds since the object was created

    // Moves 'current' towards 'target' by at most speed*dt and never overshoots
    // Used by all derived classes to fade things in and out smoothly (snow, wind...)
    static float approach(float current, float target, float speed, float dt);

public:
    explicit WorldObject(Vector2 startPosition);   // constructor: every child passes its position up to here
    virtual ~WorldObject() = default;              // VIRTUAL destructor: deleting a Tree through a WorldObject pointer cleans up properly

    // pure virtual polymorphic functions: each derived class has its own version
    virtual void update(float dt) = 0;             // for updating the clock
    virtual void draw() = 0;                       // draw the object using Raylib shapes
    virtual void reactTo(const WeatherEffect& effect) = 0;  // for every running weather

    Vector2 getPosition() const;                   // read-only access to position
};