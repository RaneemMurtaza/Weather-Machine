#pragma once                                  // stops this file from being pasted twice by mistake
#include <string>                             // std::string for the button labels
#include <vector>                             // to store the buttons
#include "raylib.h"                           // Rectangle, Color, Vector2

// All the choices a click on the bottom bar can pick. The panel just reports the choice; main.cpp decides what to do.
enum class PanelAction { None, Rain, Snow, Fog, Lightning, Breeze, Storm, Clear };

// ControlPanel = the bar of clickable buttons along tehe bottom of the window.
class ControlPanel {
private:

    // One clickable button. It knows its own area, color and label, and how to draw itself.
    class Button {
    private:
        std::string label;                    // text shown on the button
        Rectangle   bounds;                   // position and size on screen
        Color       color;                    // fill color
        Color       textColor;                // label color
        PanelAction action;                   // what this button means when clicked
        bool        hovered;                  // mouse is over it right now
        bool        held;                     // mouse is over it AND the left button is down
    public:
        Button(const std::string& text, Rectangle area, Color fill, Color textFill, PanelAction act);
        void        updateState(Vector2 mouse);   // refresh hovered/held from the mouse
        bool        isHovered() const;            // is the mouse over it?
        bool        isClicked() const;            // was it clicked this frame?
        PanelAction getAction() const;            // what it stands for
        void        draw() const;                 // draw the rounded button with its label
    };

    static constexpr float PANEL_HEIGHT = 70.0f;  // height of the whole strip in pixels

    int                 screenWidth;          // window width
    int                 screenHeight;         // window height
    std::vector<Button> buttons;              // composition: the panel HAS buttons

public:
    ControlPanel(int screenW, int screenH);   // builds all the buttons and lays them out

    PanelAction update();                     // call once per frame: returns the clicked action, or PanelAction::None
    void        draw() const;                 // draws the strip and all buttons

    float getTop() const;                     // y where the strip starts (keep the scene above this line)
    float getHeight() const;                  // strip height
};