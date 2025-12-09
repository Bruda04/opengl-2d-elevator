#pragma once
#include <string>
struct Button {
    float x, y;
    float radius;
    bool isPressed;
    float pressTimer;
    std::string label;
};