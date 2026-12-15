#include "Fog.h"                      // our own header

// ---------- FogBank (one drifting patch) ----------

FogEffect::FogBank::FogBank(Vector2 pos, float rx, float ry, float spd)
    : position(pos), radiusX(rx), radiusY(ry), speed(spd) {}  // store the four values(rX=half width,rY=half length)

void FogEffect::FogBank::drift(float dt, int screenWidth) {
    position.x += speed * dt;                                
     // slide to the right (speed*dt=distance and adding it to hor pos position.x slides it)
    if (position.x - radiusX > screenWidth) {                
         // checks if right tip of oval has crossed the screnwidth ie oval is pass the screen
        position.x = -radiusX;                                // slides the oval to the right
    }
}

void FogEffect::FogBank::draw(Color color) const {
    DrawEllipse((int)position.x, (int)position.y, radiusX, radiusY, color); // Raylib: filled oval (centre x, centre y, half width, half height, color)
}

// ---------- FogEffect ----------

FogEffect::FogEffect(int screenW, int screenH, float groundLevelY, float startIntensity)
    : WeatherEffect(screenW, screenH, groundLevelY, randomDuration(), startIntensity) { // parent first (15-20 s lifetime)

    for (int i = 0; i < BANK_COUNT; i++) {                    // create the fog patches
        Vector2 pos = { (float)GetRandomValue(0, screenWidth),
                        (float)GetRandomValue((int)(groundY * 0.35f), (int)groundY + 40) }; 
                        // Fog patch starts between 35% of groundY and 40 pixels past groundY
        float rx  = (float)GetRandomValue(150, 300);          // to pick half width
        float ry  = (float)GetRandomValue(40, 80);            // to pick half height
        float spd = (float)GetRandomValue(8, 25);             // slow drift
        banks.push_back(FogBank(pos, rx, ry, spd));//makes a bank and adds it to the end of bank vector/list
    }
} //rx=Horizontal Width Radius
//ry=Vertical Height Radius
//spd=pixels per second

void FogEffect::update(float dt) {
    WeatherEffect::update(dt);                // parent handles the timer

    for (auto& bank : banks) {                //  loop looks at every patch in bank
        bank.drift(dt, screenWidth);          // to drift the patches
    }
}

void FogEffect::draw() {
    float fade = getFade();                   // getFade gives a number bw 0 and 1 (logic in WeatherEffect)

    DrawRectangle(0, 0, screenWidth, screenHeight,
                  Fade(Color{ 205, 208, 215, 255 }, 0.35f * intensity * fade)); 
                  // a rectangle (giving illusion of foggy haze) over the whole scene
                  //Fade=Built-in Raylib function that makes the grey see-through
                  // combination of numbers=grey color
                  

    for (const auto& bank : banks) {          //number combo=slightly thicker patches over the haze
        bank.draw(Fade(Color{ 225, 228, 235, 255 }, 0.18f * intensity * fade));
    }// Loop through each fog patch in banks (read-only) and draw it on top of the background haze
}

WeatherType FogEffect::getType() const {
    return WeatherType::Fog;                  // returns Fog
}