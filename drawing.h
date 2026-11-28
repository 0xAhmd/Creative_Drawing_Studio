#pragma once

#include <vector>
#include "shapes.h"

// draws one finished (or in-progress) shape
void drawShape(const Shape& s);

// draws the polygon corners while the user is still clicking them
void drawPolygonPreview(const std::vector<Point>& points, Color color);
