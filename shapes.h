#pragma once

#include <vector>

struct Point
{
    float x, y;
};

struct Color
{
    float r, g, b;
};

const Color BLACK = {0.0f, 0.0f, 0.0f};
const Color RED = {1.0f, 0.0f, 0.0f};
const Color GREEN = {0.0f, 0.7f, 0.0f};
const Color BLUE = {0.0f, 0.0f, 1.0f};
const Color YELLOW = {1.0f, 1.0f, 0.0f};

enum Tool
{
    TOOL_POINT,
    TOOL_FREEHAND,
    TOOL_LINE,
    TOOL_RECTANGLE,
    TOOL_CIRCLE,
    TOOL_POLYGON
};

struct Shape
{
    Tool type;
    std::vector<Point> points;
    Color color;
};
