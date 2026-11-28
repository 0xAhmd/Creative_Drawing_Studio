#include <GL/freeglut.h>
#include <GL/glu.h>
#include <vector>
#include <cctype>
#include <cstdlib>
#include "config.h"
#include "shapes.h"
#include "drawing.h"
#include "toolbar.h"

using namespace std;

const int ENTER_KEY = 13;
const int ESC_KEY = 27;

// everything the user has finished drawing
vector<Shape> shapes;

// the shape that is being dragged right now
Shape currentShape;
bool isDrawing = false;

// polygon corners that were clicked but not finished yet
vector<Point> polygonPoints;

Tool selectedTool = TOOL_FREEHAND;
Color currentColor = BLACK;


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

    drawPolygonPreview(polygonPoints, currentColor);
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
