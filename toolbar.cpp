#include <GL/freeglut.h>
#include "toolbar.h"
#include "config.h"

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
