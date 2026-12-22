#include <GL/glut.h>
#include <cmath>

const int GRID = 100;

int toGrid(float v) {
    return static_cast<int>(std::round((v + 1.0f) * 0.5f * (GRID - 1)));
}

int radiusToGrid(float rNorm) {
    return static_cast<int>(std::round(rNorm * 0.5f * (GRID - 1)));
}

float toNorm(int p) {
    return -1.0f + 2.0f * p / (GRID - 1);
}

void plot8(int xc, int yc, int x, int y) {
    int pts[8][2] = {
        {xc + x, yc + y}, {xc - x, yc + y},
        {xc + x, yc - y}, {xc - x, yc - y},
        {xc + y, yc + x}, {xc - y, yc + x},
        {xc + y, yc - x}, {xc - y, yc - x}
    };
    for (int i = 0; i < 8; i++) {
        glVertex2f(toNorm(pts[i][0]), toNorm(pts[i][1]));
    }
}

void drawCircleMidpoint(float cxNorm, float cyNorm, float rNorm, float r, float g, float b) {
    int xc = toGrid(cxNorm);
    int yc = toGrid(cyNorm);
    int rad = radiusToGrid(rNorm);

    int x = 0;
    int y = rad;
    int p = 1 - rad;

    glColor3f(r, g, b);
    glBegin(GL_POINTS);

    plot8(xc, yc, x, y);
    while (x < y) {
        x++;
        if (p < 0) {
            p += 2 * x + 1;
        } else {
            y--;
            p += 2 * (x - y) + 1;
        }
        plot8(xc, yc, x, y);
    }

    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glPointSize(6.0f);

    drawCircleMidpoint( 0.00f,  0.00f, 0.72f, 0.2f, 0.6f, 1.0f); // Centered
    drawCircleMidpoint(-0.38f,  0.35f, 0.32f, 0.2f, 0.9f, 0.4f); // Upper-left
    drawCircleMidpoint( 0.40f, -0.35f, 0.28f, 0.9f, 0.3f, 0.3f); // Lower-right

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
    glutCreateWindow("Mid-Point Circle Drawing");

    glClearColor(0.08f, 0.08f, 0.10f, 1.0f);
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMainLoop();
    return 0;
}
