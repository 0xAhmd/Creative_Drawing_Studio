#include <GL/freeglut.h>
#include <cmath>
#include "drawing.h"

using namespace std;

const float PI = 3.14159265f;
const int CIRCLE_SEGMENTS = 60;

void setColor(Color c)
{
    glColor3f(c.r, c.g, c.b);
}

void drawPoint(const Shape& s)
{
    glBegin(GL_POINTS);
    glVertex2f(s.points[0].x, s.points[0].y);
    glEnd();
}

void drawFreehand(const Shape& s)
{
    if (s.points.size() < 2)
        return;

    glBegin(GL_LINE_STRIP);
    for (Point p : s.points)
        glVertex2f(p.x, p.y);
    glEnd();
}

void drawLine(const Shape& s)
{
    if (s.points.size() < 2)
        return;

    Point start = s.points[0];
    Point end = s.points[1];

    glBegin(GL_LINES);
    glVertex2f(start.x, start.y);
    glVertex2f(end.x, end.y);
    glEnd();
}

void drawRectangle(const Shape& s)
{
    if (s.points.size() < 2)
        return;

    Point corner1 = s.points[0];
    Point corner2 = s.points[1];

    glBegin(GL_LINE_LOOP);
    glVertex2f(corner1.x, corner1.y);
    glVertex2f(corner2.x, corner1.y);
    glVertex2f(corner2.x, corner2.y);
    glVertex2f(corner1.x, corner2.y);
    glEnd();
}

void drawCircle(const Shape& s)
{
    if (s.points.size() < 2)
        return;

    Point center = s.points[0];
    Point edge = s.points[1];

    // radius = distance between the center and the edge point
    float dx = edge.x - center.x;
    float dy = edge.y - center.y;
    float radius = sqrt(dx * dx + dy * dy);

    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < CIRCLE_SEGMENTS; i++)
    {
        float angle = 2 * PI * i / CIRCLE_SEGMENTS;
        glVertex2f(center.x + radius * cos(angle), center.y + radius * sin(angle));
    }
    glEnd();
}

void drawPolygon(const Shape& s)
{
    if (s.points.size() < 3)
        return;

    // filled inside
    glBegin(GL_POLYGON);
    for (Point p : s.points)
        glVertex2f(p.x, p.y);
    glEnd();

    // black border
    setColor(BLACK);
    glBegin(GL_LINE_LOOP);
    for (Point p : s.points)
        glVertex2f(p.x, p.y);
    glEnd();
}

void drawShape(const Shape& s)
{
    if (s.points.empty())
        return;

    setColor(s.color);
    glPointSize(7.0f);
    glLineWidth(2.0f);

    switch (s.type)
    {
        case TOOL_POINT:     drawPoint(s);     break;
        case TOOL_FREEHAND:  drawFreehand(s);  break;
        case TOOL_LINE:      drawLine(s);      break;
        case TOOL_RECTANGLE: drawRectangle(s); break;
        case TOOL_CIRCLE:    drawCircle(s);    break;
        case TOOL_POLYGON:   drawPolygon(s);   break;
    }
}

void drawPolygonPreview(const vector<Point>& points, Color color)
{
    if (points.empty())
        return;

    setColor(color);
    glLineWidth(2.0f);
    glPointSize(6.0f);

    glBegin(GL_LINE_STRIP);
    for (Point p : points)
        glVertex2f(p.x, p.y);
    glEnd();

    glBegin(GL_POINTS);
    for (Point p : points)
        glVertex2f(p.x, p.y);
    glEnd();
}
