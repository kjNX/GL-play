#include <cstdlib>
#include <cmath>
#include "GL/glut.h"

void init() {
    glClearColor(1.f, 1.f, 1.f, 1.0f);
    glShadeModel(GL_FLAT);
}

void drawLines() {
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2);
    glBegin(GL_LINES);
    glVertex2f(-15.5f, .5f);
    glVertex2f(15.5f, .5f);
    glEnd();
    glBegin(GL_LINES);
    glVertex2f(.5f, -15.5f);
    glVertex2f(.5f, 15.5f);
    glEnd();
}

void drawCircle(
    const float& originX,
    const float& originY,
    const float& radius,
    const int& segments,
    const int& drawType
    ) {
    glBegin(drawType);
    for(float angle{0.f}; angle < 2 * M_PI; angle += 2 * M_PI / segments) {
        const float& x = radius * sin(angle) + originX;
        const float& y = radius * cos(angle) + originY;
        glVertex2f(x, y);
    }
    glEnd();
}

void display() {
    GLfloat ang, radio = 8.f, x, y;
    glClear(GL_COLOR_BUFFER_BIT);
    glPushMatrix();
    glColor3f(1.0f, 0.0f, 0.0f);
    drawLines();
    glColor3f(1, 0, 0);
    glPointSize(4);
    drawCircle(-10, 6, 4.5, 10, GL_POINTS);
    glLineWidth(2);
    drawCircle(0, 6, 4.5, 10, GL_LINE_STRIP);
    glLineWidth(8);
    glColor3f(0, 1, 0);
    drawCircle(10, 6, 4.5, 10, GL_LINE_STRIP);
    drawCircle(10, -6, 4.5, 10, GL_POLYGON);
    glEnable(GL_LINE_STIPPLE);
    glLineWidth(4);
    glLineStipple(3, 0xAAAA);
    glColor3f(0, 0, 1);
    drawCircle(10, -6, 4.5, 10, GL_LINE_STRIP);
    drawCircle(0, -6, 4.5, 10, GL_LINE_STRIP);
    glDisable(GL_LINE_STIPPLE);
    drawCircle(-10, -6, 4.5, 10, GL_POLYGON);
    glPopMatrix();
    glFlush();
}
void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-16.f, 16., -12., 12., -12.f, 12.f);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow(argv[0]);
    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMainLoop();
    return 0;
}