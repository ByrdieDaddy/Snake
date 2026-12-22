#include "Button.h"

Button::Button(Rectangle bounds, const std::string& label, int fontSize, Color normalColor, Color hoverColor, Color textColor) :
bounds(bounds), label(label), fontSize(fontSize), normalColor(normalColor), hoverColor(hoverColor), textColor(textColor), isHovered(false) {}

bool Button::isClicked() {
    Vector2 mousePos = GetMousePosition();
    bool isHovered = CheckCollisionPointRec(mousePos, bounds);

    return isHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void Button::draw() const {
    Color currentColor = isHovered ? hoverColor : normalColor;
    DrawRectangleRec(bounds, currentColor);
    DrawRectangleLinesEx(bounds, 2.0f, DARKGRAY);

    int textWidth = MeasureText(label.c_str(), fontSize);
    int textX = static_cast<int>(bounds.x + (bounds.width - textWidth) / 2.0f);
    int textY = static_cast<int>(bounds.y + (bounds.height - fontSize) / 2.0f);

    DrawText(label.c_str(), textX, textY, fontSize, textColor);
}