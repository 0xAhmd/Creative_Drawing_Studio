#include <GL/freeglut.h>
#include <GL/glu.h>
#include <vector>
#include <cmath>
#include <cstdlib>

using namespace std;

// 1. Window settings
const int W = 800;
const int H = 600;
const int TOOLBAR_HEIGHT = 60;

// 2. Data structures
struct Point
{
    float x, y;
};

enum Tool
{
    POINT,
    FREEHAND,
    LINE,
    RECTANGLE,
    CIRCLE,
    POLYGON
};

struct Shape
{
    Tool type;
    vector<Point> points;
    float r, g, b;
};

// 3. Global drawing state
vector<Shape> shapes;
vector<Point> polygonPoints;

Tool selectedTool = FREEHAND;
float red = 0.0f;
float green = 0.0f;
float blue = 0.0f;
bool drawing = false;
Shape currentShape;

// 4. Convert mouse coordinates (top-left origin) to OpenGL coordinates.
Point convertCoordinates(int x, int y)
{
    Point p;
    p.x = static_cast<float>(x);
    p.y = static_cast<float>(H - y);
    return p;
}

// 5. Draw a circle using generated vertices.
void drawCircle(const Shape& s)
{
    if (s.points.size() < 2)
        return;

    const float dx = s.points[1].x - s.points[0].x;
    const float dy = s.points[1].y - s.points[0].y;
    const float radius = sqrt(dx * dx + dy * dy);

    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 60; ++i)
    {
        const float angle = 2.0f * 3.14159265f * i / 60.0f;
        const float x = s.points[0].x + radius * cos(angle);
        const float y = s.points[0].y + radius * sin(angle);
        glVertex2f(x, y);
    }
    glEnd();
}

// 6. Draw one saved shape.
void drawShape(const Shape& s)
{
    if (s.points.empty())
        return;

    glColor3f(s.r, s.g, s.b);
    glPointSize(7.0f);
    glLineWidth(2.0f);

    switch (s.type)
    {
        case POINT:
            glBegin(GL_POINTS);
            glVertex2f(s.points[0].x, s.points[0].y);
            glEnd();
            break;

        case FREEHAND:
            if (s.points.size() < 2)
                break;
            glBegin(GL_LINE_STRIP);
            for (const Point& p : s.points)
                glVertex2f(p.x, p.y);
            glEnd();
            break;

        case LINE:
            if (s.points.size() < 2)
                break;
            glBegin(GL_LINES);
            glVertex2f(s.points[0].x, s.points[0].y);
            glVertex2f(s.points[1].x, s.points[1].y);
            glEnd();
            break;

        case RECTANGLE:
            if (s.points.size() < 2)
                break;
            glBegin(GL_LINE_LOOP);
            glVertex2f(s.points[0].x, s.points[0].y);
            glVertex2f(s.points[1].x, s.points[0].y);
            glVertex2f(s.points[1].x, s.points[1].y);
            glVertex2f(s.points[0].x, s.points[1].y);
            glEnd();
            break;

        case CIRCLE:
            drawCircle(s);
            break;

        case POLYGON:
            if (s.points.size() < 3)
                break;

            // Filled convex polygon
            glBegin(GL_POLYGON);
            for (const Point& p : s.points)
                glVertex2f(p.x, p.y);
            glEnd();

            // Black outline
            glColor3f(0.0f, 0.0f, 0.0f);
            glBegin(GL_LINE_LOOP);
            for (const Point& p : s.points)
                glVertex2f(p.x, p.y);
            glEnd();
            break;
    }
}

// 7. Draw toolbar text.
void drawText(float x, float y, const char* text)
{
    glRasterPos2f(x, y);
    while (*text)
    {
        glutBitmapCharacter(GLUT_BITMAP_8_BY_13, *text);
        ++text;
    }
}

void drawToolbar()
{
    glColor3f(0.15f, 0.15f, 0.15f);
    glBegin(GL_QUADS);
    glVertex2f(0, H - TOOLBAR_HEIGHT);
    glVertex2f(W, H - TOOLBAR_HEIGHT);
    glVertex2f(W, H);
    glVertex2f(0, H);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(15, 580, "CREATIVE DRAWING STUDIO");
    drawText(15, 562, "TOOLS: 1 Point  2 Freehand  3 Line  4 Rectangle  5 Circle  6 Polygon");
    drawText(15, 544, "COLORS: R Red  G Green  B Blue  Y Yellow | C Clear | ENTER Finish Polygon | ESC Exit");
}

// 8. Display callback: redraw every saved shape.
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    for (const Shape& s : shapes)
        drawShape(s);

    // Preview the shape currently being drawn.
    if (drawing)
        drawShape(currentShape);

    // Preview the unfinished polygon as a connected path.
    if (!polygonPoints.empty())
    {
        glColor3f(red, green, blue);
        glLineWidth(2.0f);
        glBegin(GL_LINE_STRIP);
        for (const Point& p : polygonPoints)
            glVertex2f(p.x, p.y);
        glEnd();

        glPointSize(6.0f);
        glBegin(GL_POINTS);
        for (const Point& p : polygonPoints)
            glVertex2f(p.x, p.y);
        glEnd();
    }

    drawToolbar();
    glutSwapBuffers();
}

// 9. Mouse-button callback: start and finish shapes.
void mouse(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON)
        return;

    // Do not start drawings inside the toolbar.
    if (y < TOOLBAR_HEIGHT && state == GLUT_DOWN)
        return;

    const Point p = convertCoordinates(x, y);

    if (state == GLUT_DOWN)
    {
        if (selectedTool == POLYGON)
        {
            polygonPoints.push_back(p);
        }
        else if (selectedTool == POINT)
        {
            Shape s;
            s.type = POINT;
            s.points.push_back(p);
            s.r = red;
            s.g = green;
            s.b = blue;
            shapes.push_back(s);
        }
        else
        {
            drawing = true;
            currentShape.type = selectedTool;
            currentShape.points.clear();
            currentShape.points.push_back(p);
            currentShape.r = red;
            currentShape.g = green;
            currentShape.b = blue;
        }
    }
    else if (state == GLUT_UP && drawing)
    {
        if (currentShape.type != FREEHAND)
        {
            if (currentShape.points.size() == 1)
                currentShape.points.push_back(p);
            else
                currentShape.points[1] = p;
        }
        else if (currentShape.points.size() == 1)
        {
            currentShape.points.push_back(p);
        }

        shapes.push_back(currentShape);
        drawing = false;
    }

    glutPostRedisplay();
}

// 10. Mouse-motion callback: update a shape while dragging.
void motion(int x, int y)
{
    if (!drawing)
        return;

    const Point p = convertCoordinates(x, y);

    if (currentShape.type == FREEHAND)
    {
        currentShape.points.push_back(p);
    }
    else
    {
        if (currentShape.points.size() == 1)
            currentShape.points.push_back(p);
        else
            currentShape.points[1] = p;
    }

    glutPostRedisplay();
}

// 11. Keyboard callback: select tools, colors, and commands.
void keyboard(unsigned char key, int, int)
{
    switch (key)
    {
        // Drawing tools
        case '1': selectedTool = POINT; break;
        case '2': selectedTool = FREEHAND; break;
        case '3': selectedTool = LINE; break;
        case '4': selectedTool = RECTANGLE; break;
        case '5': selectedTool = CIRCLE; break;
        case '6': selectedTool = POLYGON; break;

        // Drawing colors
        case 'r': case 'R': red = 1.0f; green = 0.0f; blue = 0.0f; break;
        case 'g': case 'G': red = 0.0f; green = 0.7f; blue = 0.0f; break;
        case 'b': case 'B': red = 0.0f; green = 0.0f; blue = 1.0f; break;
        case 'y': case 'Y': red = 1.0f; green = 1.0f; blue = 0.0f; break;

        // Clear the drawing board
        case 'c': case 'C':
            shapes.clear();
            polygonPoints.clear();
            drawing = false;
            break;

        // Enter finishes a polygon (ASCII code 13).
        case 13:
            if (polygonPoints.size() >= 3)
            {
                Shape s;
                s.type = POLYGON;
                s.points = polygonPoints;
                s.r = red;
                s.g = green;
                s.b = blue;
                shapes.push_back(s);
                polygonPoints.clear();
            }
            break;

        // Escape exits the application.
        case 27:
            exit(0);
            break;
    }

    glutPostRedisplay();
}

// 12. OpenGL initialization.
void initialize()
{
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, W, 0, H);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// 13. Program entry point.
int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(W, H);
    glutCreateWindow("Creative Drawing Studio");

    initialize();

    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}
