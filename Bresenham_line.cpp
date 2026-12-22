#include <GL/glut.h>
#include <cmath>
#include <cstdlib>

const int GRID = 100;

int toGrid(float v) {
    return static_cast<int>(std::round((v + 1.0f) * 0.5f * (GRID - 1)));
}

float toNorm(int p) {
    return -1.0f + 2.0f * p / (GRID - 1);
}

void drawBresenham(float x0n, float y0n, float x1n, float y1n, float r, float g, float b) {
    int x0 = toGrid(x0n), y0 = toGrid(y0n);
    int x1 = toGrid(x1n), y1 = toGrid(y1n);

    int dx = std::abs(x1 - x0);
    int dy = std::abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;

    glColor3f(r, g, b);
    glBegin(GL_POINTS);

    if (dx >= dy) {
        // |m| <= 1: step along x
        int err = 2 * dy - dx;
        int x = x0, y = y0;
        for (int i = 0; i <= dx; i++) {
            glVertex2f(toNorm(x), toNorm(y));
            if (err >= 0) {
                y += sy;
                err -= 2 * dx;
            }
            err += 2 * dy;
            x += sx;
        }
    } else {
        // |m| > 1: step along y
        int err = 2 * dx - dy;
        int x = x0, y = y0;
        for (int i = 0; i <= dy; i++) {
            glVertex2f(toNorm(x), toNorm(y));
            if (err >= 0) {
                x += sx;
                err -= 2 * dy;
            }
            err += 2 * dx;
            y += sy;
        }
    }

    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glPointSize(6.0f);

    drawBresenham(-0.85f, -0.45f,  0.85f,  0.35f, 0.2f, 0.6f, 1.0f); // Shallow +m (|m| < 1)
    drawBresenham(-0.80f,  0.40f,  0.80f, -0.30f, 0.2f, 0.9f, 0.4f); // Shallow -m (|m| < 1)
    drawBresenham(-0.45f, -0.85f,  0.35f,  0.85f, 0.8f, 0.4f, 0.3f); // Steep +m (|m| >= 1)
    drawBresenham( 0.40f, -0.80f, -0.30f,  0.80f, 0.7f, 0.7f, 0.7f); // Steep -m (|m| >= 1)
    drawBresenham( 0.00f, -0.85f,  0.00f,  0.85f, 0.1f, 0.9f, 0.9f); // Vertical (|m| >= 1)

    glutSwapBuffers();
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(720, 720);
    glutCreateWindow("Bresenham Line Drawing");

    glClearColor(0.08f, 0.08f, 0.10f, 1.0f);
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMainLoop();
    return 0;
}
