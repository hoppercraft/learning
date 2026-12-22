#include <GL/glut.h>
#include <algorithm>
#include <cmath>

const int GRID = 100;

float toGrid(float v) {
    return (v + 1.0f) * 0.5f * (GRID - 1);
}

float toNorm(int p) {
    return -1.0f + 2.0f * p / (GRID - 1);
}

void drawDDA(float x0n, float y0n, float x1n, float y1n, float r, float g, float b) {
    float x0 = toGrid(x0n), y0 = toGrid(y0n);
    float x1 = toGrid(x1n), y1 = toGrid(y1n);

    int steps = std::max(std::abs(x1 - x0), std::abs(y1 - y0));
    if (steps == 0) return;

    float dx = (x1 - x0) / steps;
    float dy = (y1 - y0) / steps;
    float x = x0, y = y0;

    glColor3f(r, g, b);
    glBegin(GL_POINTS);
    for (int i = 0; i <= steps; i++) {
        glVertex2f(toNorm(std::round(x)), toNorm(std::round(y)));
        x += dx;
        y += dy;
    }
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glPointSize(6.0f);

    drawDDA(-0.85f, -0.70f,  0.85f,  0.65f, 0.2f, 0.6f, 1.0f); // Positive diagonal
    drawDDA(-0.80f,  0.75f,  0.80f, -0.60f, 0.2f, 0.9f, 0.4f); // Negative slope
    drawDDA(-0.90f,  0.00f,  0.90f,  0.00f, 1.0f, 0.7f, 0.2f); // Horizontal
    drawDDA( 0.00f, -0.85f,  0.00f,  0.85f, 0.9f, 0.9f, 0.9f); // Vertical
    drawDDA(-0.60f, -0.80f,  0.50f,  0.85f, 0.1f, 0.9f, 0.9f); // Steep

    glutSwapBuffers();
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h); // Full window, no letterbox border
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(720, 720);
    glutCreateWindow("DDA Line Drawing");

    glClearColor(0.08f, 0.08f, 0.10f, 1.0f);
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMainLoop();
    return 0;
}
