#include "Lightning.h"                  // our own header
#include <cmath>                              // for comparing distances

int   LightningEffect::totalStrikes = 0;       // static members are defined once, here
float LightningEffect::lastStrikeX  = -1000.0f; // far off-screen, so the very first strike can land anywhere

LightningEffect::LightningEffect(int screenW, int screenH, float groundLevelY)
    : WeatherEffect(screenW, screenH, groundLevelY, FLASH_TIME + SCORCH_TIME, 1.0f), // lifetime = flash + scorch (about 5.4 s, not 15-20, because it is a single strike)
      strikePoint{ 0.0f, 0.0f },              // placeholder, set below
      thunder(),                              // start with an empty Sound (all zeros)
      soundLoaded(false) {                    // nothing loaded yet

    float x = (float)GetRandomValue(80, screenWidth - 80);            // pick a random spot, away from the edges
    for (int tries = 0; tries < 20 && fabsf(x - lastStrikeX) < 150.0f; tries++) {
        x = (float)GetRandomValue(80, screenWidth - 80);              // too close to the last strike? pick again (max 20 tries)
    }//fabsf calculates the +ve diff bw floats
    lastStrikeX = x;                          //shared static horizontal position remembered from the previous strike 
    strikePoint = { x, groundY };             // strikePoint=(x, y) ground point for the current strike
    totalStrikes++;                           // count this strike

    buildBolt();                              // make the zig-zag shape 

    thunder = LoadSound("assets/audio/thunder.wav");                  // load the sound file (path is relative to where the program runs)
    soundLoaded = thunder.frameCount > 0;     // if the file was missing, frameCount stays 0
    if (soundLoaded) {
        PlaySound(thunder);                   // play the thunder immediately
    }//PlaySound=raylib func
}
LightningEffect::LightningEffect(int screenW, int screenH, float groundLevelY, float targetX)
    : WeatherEffect(screenW, screenH, groundLevelY, FLASH_TIME + SCORCH_TIME, 1.0f),
      strikePoint{ 0.0f, 0.0f },
      thunder(),
      soundLoaded(false) {

    float x = targetX;
    if (x < 80.0f) x = 80.0f;
    if (x > screenWidth - 80.0f) x = (float)(screenWidth - 80);

    lastStrikeX = x;
    strikePoint = { x, groundY };
    totalStrikes++;

    buildBolt();

    thunder = LoadSound("assets/audio/thunder.wav");
    soundLoaded = thunder.frameCount > 0;
    if (soundLoaded) {
        PlaySound(thunder);
    }
}

LightningEffect::~LightningEffect() {
    if (soundLoaded) {
        UnloadSound(thunder);                 // give the sound memory back
    }//UnloadSound=raylib func
}

void LightningEffect::buildBolt() {
    const int segments = 10;                                          // the zig-zag bolt is made of 10 straight pieces
    float startX = strikePoint.x + (float)GetRandomValue(-60, 60);    
    // the bolt starts in the sky and falls to strikePoint in a slanting line (pixels are chosen bw 60 and -60)

    bolt.push_back(Vector2{ startX, 0.0f });                          // start point at top of screen (y = 0)
    for (int i = 1; i < segments; i++) {                              // loop through middle points
        float t = (float)i / segments;                                // how far down we are (0 to 1)if i=0,t=0.1 so its 10% of the way down
        float x = startX + (strikePoint.x - startX) * t               // straight slanting line from start to strike point
                  + (float)GetRandomValue(-25, 25);                 // wiggle left/right up to 25 px for zig-zag
        bolt.push_back(Vector2{ x, groundY * t });                    // save next zig-zag point
    }
    bolt.push_back(strikePoint);                                     // save final hit point
} 

void LightningEffect::update(float dt) {
    WeatherEffect::update(dt);                // let parent advance timer
}

void LightningEffect::draw() {
    if (elapsed < FLASH_TIME) {                                       // only during the first 0.4 seconds since flashtime=0.4s
        float flash = 1.0f - elapsed / FLASH_TIME;                    // starts at 1 (bright) and drops to 0 gradually

        DrawRectangle(0, 0, screenWidth, screenHeight, Fade(WHITE, 0.5f * flash)); // whole screen flashes semi transparent white

        for (size_t i = 0; i + 1 < bolt.size(); i++) {                // loop goes through all pairs of points of a bolt
            DrawLineEx(bolt[i], bolt[i + 1], 8.0f, Fade(Color{ 150, 180, 255, 255 }, 0.4f * flash)); //  blue glow that shows around the line
            DrawLineEx(bolt[i], bolt[i + 1], 3.0f, Fade(WHITE, flash));                              //  white core of the line
        }
    }

    float alpha = getScorchAlpha();                                   // how black the mark should be right now (0 to 1)
    if (alpha > 0.0f)
    //if theres no scorch
    {
        DrawEllipse((int)strikePoint.x, (int)strikePoint.y + 6,
                    30.0f, 10.0f, Fade(BLACK, 0.85f * alpha));       
                     //draws a 30.0f wide, 10.0f tall semi-transparent(85%) black oval just below strikePoint
    }
}//alpha=opacity in raylib,its value is bw 0.0 and 1.0

WeatherType LightningEffect::getType() const {
    return WeatherType::Lightning;            // returns Lightning
}

Vector2 LightningEffect::getStrikePosition() const {
    return strikePoint;                       // getter
}

float LightningEffect::getScorchAlpha() const {
    float left = duration - elapsed;          // how many seconds remain (total lifetime minus time passed)
    float alpha = left;                
    if (alpha < 0.0f) alpha = 0.0f;           
    if (alpha > 1.0f) alpha = 1.0f;
    //keeps alpha bw 0.0 and 1.0f so its never less than invisible or more than maximum
    return alpha;                             
}

int LightningEffect::getTotalStrikes() {
    return totalStrikes;                      //getter
}
