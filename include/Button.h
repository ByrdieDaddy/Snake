#pragma once
#include "raylib.h"
#include <string>

struct Button {
    Rectangle bounds;
    std::string label;
    int fontSize;
    Color normalColor;
    Color hoverColor;
    Color textColor;
    bool isHovered;

    Button(Rectangle bounds, const std::string& label, int fontSize = 20, Color normalColor = LIGHTGRAY, Color hoverColor = GRAY, Color textColor = BLACK);
    bool isClicked();
    void draw() const;
};