#pragma once                                   // include guard
#include <vector>                              // std::vector, the lists we store things in
#include <memory>                              // std::unique_ptr, smart pointers that delete automatically
#include "raylib.h"                            // Vector2 and Raylib types
#include "TimeCycle.h"                         // the clock class (same folder)
#include "../weather/WeatherEffect.h"          // base class of all weather 
#include "../world/WorldObject.h"              // base class of house/tree/pond 

// WorldManager = the boss of the whole scene.
// It OWNS the clock, the weather list and the landscape list (composition),
// and it is the only place where weather and landscape meet.
class WorldManager {
private:
    int   screenWidth;                         // window width in pixels
    int   screenHeight;                        // window height in pixels
    float groundY;                             // y-coordinate where the ground starts (everything above is sky)

    TimeCycle timeCycle;                       // composition: WorldManager has-a TimeCycle
    std::vector<Vector2> stars;                
    // fixed random star positions, shown at night(a vector of datatype Vector2 named stars)

    std::vector<std::unique_ptr<WeatherEffect>> weatherEffects; 
    // polymorphic list containing smart pointers to the objects of class WeatherEffect

    std::vector<std::unique_ptr<WorldObject>>   worldObjects;   
    // polymorphic list comtaining smart pointers to objects of class WorldObject


    // small private helpers, one per drawing layer
    void drawSky();                            // fills the background with the current sky color
    void drawStars();                          // fading-in stars at night 
    void drawGround();                         // the grass strip
    void drawNightOverlay();                   // dark see-through layer over the scene at night
    void drawClock();                          // in-world time shown top-left

public:
    WorldManager(int width, int height, float groundLevelY); // sets up the world size

    float getWeatherIntensity() const;        // read the intensity of the active weather

    void addWeather(std::unique_ptr<WeatherEffect> effect);  
    // called when a button is clicked(takes a smart pointer to a WeatherEffect object)

    void addObject(std::unique_ptr<WorldObject> object);     
    // called once at start to place house, tree, pond(takes smart pointer to a WorldObject object)

    void clearWeather();                       // removes all running weather

    void update(float dt);                     // one simulation step (dt = seconds since last frame)
    void draw();                               // draws every layer back-to-front

    float getGroundY() const;                  // lets other classes place objects on the ground
    const TimeCycle& getTimeCycle() const;     // read-only access to the clock (const reference: look, don't touch)
};
