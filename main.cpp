#include <GL/freeglut.h>
#include <GL/glu.h>
#include <vector>
#include <cmath>
#include <cctype>
#include <cstdlib>

using namespace std;

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;
const int TOOLBAR_HEIGHT = 60;

const float PI = 3.14159265f;
const int CIRCLE_SEGMENTS = 60;

const int ENTER_KEY = 13;
const int ESC_KEY = 27;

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
    vector<Point> points;
    Color color;
};

// everything the user has finished drawing
vector<Shape> shapes;

// the shape that is being dragged right now
Shape currentShape;
bool isDrawing = false;

// polygon corners that were clicked but not finished yet
vector<Point> polygonPoints;

Tool selectedTool = TOOL_FREEHAND;
Color currentColor = BLACK;


void setColor(Color c)
{
    glColor3f(c.r, c.g, c.b);
}

// the mouse gives y from the top, OpenGL wants y from the bottom
Point convertCoordinates(int x, int y)
{
    Point p;
    p.x = x;
    p.y = WINDOW_HEIGHT - y;
    return p;
}

Shape createShape(Tool type, Color color)
{
    Shape s;
    s.type = type;
    s.color = color;
    return s;
}


// ----- drawing each kind of shape -----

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

// shows the polygon corners while the user is still clicking them
void drawPolygonPreview()
{
    if (polygonPoints.empty())
        return;

    setColor(currentColor);
    glLineWidth(2.0f);
    glPointSize(6.0f);

    glBegin(GL_LINE_STRIP);
    for (Point p : polygonPoints)
        glVertex2f(p.x, p.y);
    glEnd();

    glBegin(GL_POINTS);
    for (Point p : polygonPoints)
        glVertex2f(p.x, p.y);
    glEnd();
}


// ----- toolbar -----

void drawText(float x, float y, const char* text)
{
    glRasterPos2f(x, y);
    for (int i = 0; text[i] != '\0'; i++)
        glutBitmapCharacter(GLUT_BITMAP_8_BY_13, text[i]);
}

void drawToolbar()
{
    // dark background at the top of the window
    glColor3f(0.15f, 0.15f, 0.15f);
    glBegin(GL_QUADS);
    glVertex2f(0, WINDOW_HEIGHT - TOOLBAR_HEIGHT);
    glVertex2f(WINDOW_WIDTH, WINDOW_HEIGHT - TOOLBAR_HEIGHT);
    glVertex2f(WINDOW_WIDTH, WINDOW_HEIGHT);
    glVertex2f(0, WINDOW_HEIGHT);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(15, WINDOW_HEIGHT - 20, "CREATIVE DRAWING STUDIO");
    drawText(15, WINDOW_HEIGHT - 38, "TOOLS: 1 Point  2 Freehand  3 Line  4 Rectangle  5 Circle  6 Polygon");
    drawText(15, WINDOW_HEIGHT - 56, "COLORS: R Red  G Green  B Blue  Y Yellow | C Clear | ENTER Finish Polygon | ESC Exit");
}


// ----- actions -----

// called when the left mouse button is pressed
void startDrawing(Point p)
{
    if (selectedTool == TOOL_POLYGON)
    {
        // a polygon is made of many clicks, so just save the corner
        polygonPoints.push_back(p);
    }
    else if (selectedTool == TOOL_POINT)
    {
        // a point is finished right away
        Shape dot = createShape(TOOL_POINT, currentColor);
        dot.points.push_back(p);
        shapes.push_back(dot);
    }
    else
    {
        // line, rectangle, circle and freehand are finished when the mouse is released
        currentShape = createShape(selectedTool, currentColor);
        currentShape.points.push_back(p);
        isDrawing = true;
    }
}

// called while the mouse is moving (and when it is released)
void updateCurrentShape(Point p)
{
    if (currentShape.type == TOOL_FREEHAND)
    {
        // freehand keeps every point of the path
        currentShape.points.push_back(p);
    }
    else if (currentShape.points.size() == 1)
    {
        // other shapes only need a start point and an end point
        currentShape.points.push_back(p);
    }
    else
    {
        currentShape.points[1] = p;
    }
}

void finishPolygon()
{
    if (polygonPoints.size() < 3)
        return;

    Shape polygon = createShape(TOOL_POLYGON, currentColor);
    polygon.points = polygonPoints;
    shapes.push_back(polygon);
    polygonPoints.clear();
}

void clearBoard()
{
    shapes.clear();
    polygonPoints.clear();
    isDrawing = false;
}


// ----- glut callbacks -----

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    for (const Shape& s : shapes)
        drawShape(s);

    if (isDrawing)
        drawShape(currentShape);

    drawPolygonPreview();
    drawToolbar();

    glutSwapBuffers();
}

void mouse(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON)
        return;

    Point p = convertCoordinates(x, y);

    if (state == GLUT_DOWN)
    {
        // clicks on the toolbar should not draw anything
        if (y < TOOLBAR_HEIGHT)
            return;

        startDrawing(p);
    }
    else if (state == GLUT_UP && isDrawing)
    {
        updateCurrentShape(p);
        shapes.push_back(currentShape);
        isDrawing = false;
    }

    glutPostRedisplay();
}

void motion(int x, int y)
{
    if (!isDrawing)
        return;

    updateCurrentShape(convertCoordinates(x, y));
    glutPostRedisplay();
}

void keyboard(unsigned char key, int, int)
{
    // tolower so that both 'r' and 'R' work
    switch (tolower(key))
    {
        case '1': selectedTool = TOOL_POINT;     break;
        case '2': selectedTool = TOOL_FREEHAND;  break;
        case '3': selectedTool = TOOL_LINE;      break;
        case '4': selectedTool = TOOL_RECTANGLE; break;
        case '5': selectedTool = TOOL_CIRCLE;    break;
        case '6': selectedTool = TOOL_POLYGON;   break;

        case 'r': currentColor = RED;    break;
        case 'g': currentColor = GREEN;  break;
        case 'b': currentColor = BLUE;   break;
        case 'y': currentColor = YELLOW; break;

        case 'c': clearBoard(); break;

        case ENTER_KEY: finishPolygon(); break;
        case ESC_KEY:   exit(0);
    }

    glutPostRedisplay();
}

void init()
{
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

    // 2D view where 1 unit = 1 pixel
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WINDOW_WIDTH, 0, WINDOW_HEIGHT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutCreateWindow("Creative Drawing Studio");

    init();

    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}
