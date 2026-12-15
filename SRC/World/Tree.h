#pragma once                                  // include guard
#include <vector>                             // to store leaf clusters and branches
#include "WorldObject.h"                      // the parent class

// Tree IS-A WorldObject
// Wind: leaves sway (Breeze = gentle, Storm = fast, and 2-3 branches fall off)
// Snow: leaves get a white cover. Lightning close by: the tree turns black for a few seconds
class Tree : public WorldObject {
private:

    // One round clump of leaves
    class LeafCluster
    /*LeafCluster is nested inside Tree and not inherited
     bcz LeafCLuster is not a standalone WorldObject so it cant 
    have an is-a relation with worlobject(same goes for branch)*/
    {
    private:
        Vector2 offset;                      
         // position relative to the tree's base(x (horizontal offset): How many pixels to the left (-) or right (+) of the trunk's bottom-center this clump sits.

      //y (vertical offset): How many pixels up (-, since Y increases downward in Raylib) from the ground/base of the trunk this clump sits.
        float   radius;                       // size of the clump(named radius bcz every clump is a circle)
        Color   color;                        // leaf color
        float   swayFactor;                   // how much of the wind sway this clump gets when there's wind
    public:
        LeafCluster(Vector2 offsetFromBase, float r, Color leafColor, float sway);  // constructor
        void draw(Vector2 treeBase, float swayOffset, float snowCover, float scorch) const;
    };

    // One branch that can break off in a storm, fall, lie on the ground, then grow back
    class Branch {
    public:
        enum class State { Attached, Falling, Resting };   // the three stages of a branch's life
    private:
        Vector2 homeCenter;                   // where the branch sits when attached
        float   homeAngle;                    // its direction when attached
        float   length;                       // branch length in pixels
        Vector2 center;                       // current middle point (changes while falling)
        float   angle;                        // current direction (changes while falling)
        Vector2 velocity;                     // current movement speed while falling
        float   spin;                         // rotation speed while falling
        State   state;                        // Attached, Falling or Resting
        float   restTimer;                    // seconds spent lying on the ground
        float   opacity;                      // 1 = fully visible; fades out before regrowing
        bool    armed;                        // true = this branch is going to fall during the current storm(target branch of the wind)
        float   dropAt;                       // storm time (seconds) at which it falls
    public:
        Branch(Vector2 centerPoint, float len, float ang);  // constructor
        void arm(bool willFall);              // called when a storm starts: decide whether and when this branch falls
        bool isDue(float stormTime) const;    // is it time for this branch to fall?
        void detach();                        // break off and start falling
        void update(float dt, float landY);   // fall / rest / regrow
        void draw(float swayOffset) const;    // draw the branch and its leaf tuft
    };

    float windStrength;                       // current smoothed wind strength, 0..1
    float windTarget;                         // strength asked for this frame by the weather (set in reactTo)
    float swayPhase;                          // angle of the swing, advanced every frame
    float swayOffset;                         // how many pixels the leaves are pushed sideways right now
    float snowCover;                          // 0 = no snow, 1 = covered in snow
    float scorch;                             // 0 = normal, 1 = black from a lightning strike
    float stormTimer;                         // seconds since the current storm started
    bool  snowing;                            // flags set by reactTo and cleared by update
    bool  struck;
    bool  stormNow;
    bool  stormRunning;                       // true while a storm is in progress (to notice when one starts)

    std::vector<LeafCluster> clusters;        // composition: the tree HAS leaf clusters...
    std::vector<Branch>      branches;        // ...and branches

public:
    explicit Tree(Vector2 basePosition);    
      // the Tree constructor, which takes the basePosition to build the tree at that spot, while explicit prevents accidental implicit conversion from a Vector2 to a Tree
    void update(float dt) override;
    void draw() override;
    void reactTo(const WeatherEffect& effect) override;
};