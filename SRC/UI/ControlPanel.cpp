#include "ControlPanel.h"                     // our own header


ControlPanel::Button::Button(const std::string& text, Rectangle area, Color fill, Color textFill, PanelAction act)
    : label(text), bounds(area), color(fill), textColor(textFill), action(act),
      hovered(false), held(false) {}          // a new button starts untouched

void ControlPanel::Button::updateState(Vector2 mouse) {
    hovered = CheckCollisionPointRec(mouse, bounds);          // Raylib: is the mouse point inside the rectangle?
    held = hovered && IsMouseButtonDown(MOUSE_BUTTON_LEFT);   // pressed look only while the left button is held over it
}

bool ControlPanel::Button::isHovered() const {
    return hovered;                           // getter fuc
}

bool ControlPanel::Button::isClicked() const {
    return hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT); // true only on the single frame the left button goes down
}

PanelAction ControlPanel::Button::getAction() const {
    return action;                            // getter func
}

void ControlPanel::Button::draw() const {
    DrawRectangleRounded(bounds, 0.3f, 8, color);             //draws the main button box with soft rouded corners

    if (held) {
        DrawRectangleRounded(bounds, 0.3f, 8, Fade(BLACK, 0.3f));   // darker while pressed
    } else if (hovered) {
        DrawRectangleRounded(bounds, 0.3f, 8, Fade(WHITE, 0.25f));  // lighter while hovered
    }

    int fontSize = 18;                                        // label size
    int textWidth = MeasureText(label.c_str(), fontSize);     // Raylib: finds how wide the text is in pixels (c_str() gives plainn text to Raylib)
    DrawText(label.c_str(),
             (int)(bounds.x + (bounds.width - textWidth) / 2),         // centred horizontally
             (int)(bounds.y + (bounds.height - fontSize) / 2),         // centred vertically
             fontSize, textColor);
}

// ---------- ControlPanel ----------

ControlPanel::ControlPanel(int screenW, int screenH)
    : screenWidth(screenW), screenHeight(screenH) {

    const int   count     = 7;                // number of buttons
    const float gap       = 10.0f;            // space between buttons
    const float maxWidth  = 130.0f;           // buttons never get wider than this
    const float height    = 44.0f;            // button height

    float width = (screenWidth - gap * (count + 1)) / count;  // share the window width equally...
    if (width > maxWidth) width = maxWidth;                   // ...but cap it on very wide windows

    float totalWidth = count * width + (count - 1) * gap;     // width of the whole row of buttons
    float x = (screenWidth - totalWidth) / 2.0f;              // start so the row is centred
    float y = getTop() + (PANEL_HEIGHT - height) / 2.0f;      // vertically centred inside the strip

    // Small helper: creates the next button and moves x to the right for the one after it.
    auto addButton = [&](const std::string& text, Color fill, Color textFill, PanelAction act) {
        buttons.emplace_back(text, Rectangle{ x, y, width, height }, fill, textFill, act);
        x += width + gap;
    };

    addButton("Rain",      Color{  70, 130, 210, 255 }, WHITE,                     PanelAction::Rain);
    addButton("Snow",      Color{ 170, 200, 230, 255 }, Color{ 30, 40, 60, 255 },  PanelAction::Snow);
    addButton("Fog",       Color{ 150, 155, 165, 255 }, WHITE,                     PanelAction::Fog);
    addButton("Lightning", Color{ 230, 190,  40, 255 }, Color{ 40, 30, 0, 255 },   PanelAction::Lightning);
    addButton("Breeze",    Color{  80, 170, 160, 255 }, WHITE,                     PanelAction::Breeze);   // wind, gentle mode
    addButton("Storm",     Color{  90,  90, 130, 255 }, WHITE,                     PanelAction::Storm);    // wind, severe mode
    addButton("Clear",     Color{ 190,  80,  80, 255 }, WHITE,                     PanelAction::Clear);    // stop all weather
}

PanelAction ControlPanel::update() {
    Vector2 mouse = GetMousePosition();       // Raylib: current mouse x and y positions on the screen
    PanelAction result = PanelAction::None;   // nothing clicked yet
    bool overButton = false;                  // is the mouse over any button?

    for (auto& button : buttons) {
        button.updateState(mouse);            // refresh hover/pressed look
        if (button.isHovered()) {
            overButton = true;
        }
        if (result == PanelAction::None && button.isClicked()) {
            result = button.getAction();      // remember the first button clicked this frame
        }
    }

    SetMouseCursor(overButton ? MOUSE_CURSOR_POINTING_HAND : MOUSE_CURSOR_DEFAULT);  // hand cursor over buttons, normal arrow elsewhere
    return result;                            // main.cpp reacts to this
}

void ControlPanel::draw() const {
    DrawRectangle(0, (int)getTop(), screenWidth, (int)PANEL_HEIGHT, Fade(BLACK, 0.6f));  // dark see-through strip behind the buttons

    for (const auto& button : buttons) {
        button.draw();                        // each button draws itself
    }
}

float ControlPanel::getTop() const {
    return (float)screenHeight - PANEL_HEIGHT;   // the strip sits at the very bottom of the window
}

float ControlPanel::getHeight() const {
    return PANEL_HEIGHT;                      // getter
}