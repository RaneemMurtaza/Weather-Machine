#include "WorldObject.h"                      // our own header

WorldObject::WorldObject(Vector2 startPosition)
    : position(startPosition),                // remember where the object stands
      time(0.0f) {}                           // the clock starts at zero

void WorldObject::update(float dt) {
    time += dt;                               // progress the time
}

Vector2 WorldObject::getPosition() const {
    return position;                          // simple getter
}

float WorldObject::approach(float current, float target, float speed, float dt) {   
    float step = speed * dt;                                                        //distance
    if (current < target) {                                                         // if we are behind the target, we need to move
        current += step;                                                            // step toward target
        if (current > target) current = target;                                     // snap to target if we stepped past it
    } else if (current > target) {                                                  // if we are ahead the target, we need to move back
        current -= step;                                                            // step back toward target
        if (current < target) current = target;                                     // snap to target if we stepped past it
    }                                                                               // if current == target already, do nothing
    return current;                                                                 
}                                                                                   