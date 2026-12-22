#include <GL/glut.h>
#include <algorithm>
#include <cmath>
#include <cstdlib>

const int GRID = 400;

int toGrid(float v) {
    return static_cast<int>(std::round((v + 1.0f) * 0.5f * (GRID - 1)));
}

int radToGrid(float r) {
    return static_cast<int>(std::round(r * 0.5f * (GRID - 1)));
}

float toNorm(int p) {
    return -1.0f + 2.0f * p / (GRID - 1);
}

void drawDDA(float x0n, float y0n, float x1n, float y1n) {
    int x0 = toGrid(x0n), y0 = toGrid(y0n);
    int x1 = toGrid(x1n), y1 = toGrid(y1n);
    int steps = std::max(std::abs(x1 - x0), std::abs(y1 - y0));
    if (steps == 0) return;

    float dx = (x1 - x0) / static_cast<float>(steps);
    float dy = (y1 - y0) / static_cast<float>(steps);
    float x = static_cast<float>(x0), y = static_cast<float>(y0);

    glBegin(GL_POINTS);
    for (int i = 0; i <= steps; i++) {
        glVertex2f(toNorm(static_cast<int>(std::round(x))),
                   toNorm(static_cast<int>(std::round(y))));
        x += dx;
        y += dy;
    }
    glEnd();
}

void drawBLA(float x0n, float y0n, float x1n, float y1n) {
    int x0 = toGrid(x0n), y0 = toGrid(y0n);
    int x1 = toGrid(x1n), y1 = toGrid(y1n);
    int dx = std::abs(x1 - x0), dy = std::abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int x = x0, y = y0;

    glBegin(GL_POINTS);
    if (dx >= dy) {
        int err = 2 * dy - dx;
        for (int i = 0; i <= dx; i++) {
            glVertex2f(toNorm(x), toNorm(y));
            if (err >= 0) { y += sy; err -= 2 * dx; }
            err += 2 * dy;
            x += sx;
        }
    } else {
        int err = 2 * dx - dy;
        for (int i = 0; i <= dy; i++) {
            glVertex2f(toNorm(x), toNorm(y));
            if (err >= 0) { x += sx; err -= 2 * dy; }
            err += 2 * dx;
            y += sy;
        }
    }
    glEnd();
}

void plot8(int xc, int yc, int x, int y) {
    int pts[8][2] = {
        {xc + x, yc + y}, {xc - x, yc + y}, {xc + x, yc - y}, {xc - x, yc - y},
        {xc + y, yc + x}, {xc - y, yc + x}, {xc + y, yc - x}, {xc - y, yc - x}
    };
    for (int i = 0; i < 8; i++) {
        glVertex2f(toNorm(pts[i][0]), toNorm(pts[i][1]));
    }
}

void drawCircleMidpoint(float cxn, float cyn, float rn) {
    int xc = toGrid(cxn), yc = toGrid(cyn), r = radToGrid(rn);
    int x = 0, y = r, p = 1 - r;

    glBegin(GL_POINTS);
    plot8(xc, yc, x, y);
    while (x < y) {
        x++;
        if (p < 0) p += 2 * x + 1;
        else { y--; p += 2 * (x - y) + 1; }
        plot8(xc, yc, x, y);
    }
    glEnd();
}

void drawThickTireMidpoint(float cxn, float cyn, float rInner, float rOuter) {
    int steps = std::max(1, radToGrid(rOuter - rInner) * 2);
    for (int i = 0; i <= steps; i++) {
        float r = rInner + (rOuter - rInner) * i / steps;
        drawCircleMidpoint(cxn, cyn, r);
    }
}

void drawArcDDA(float cxn, float cyn, float rn, float a0Deg, float a1Deg) {
    int steps = std::max(1, static_cast<int>(std::fabs(a1Deg - a0Deg) * 3.0f));
    float prevX = cxn + rn * std::cos(a0Deg * 3.14159265f / 180.0f);
    float prevY = cyn + rn * std::sin(a0Deg * 3.14159265f / 180.0f);
    for (int i = 1; i <= steps; i++) {
        float ang = (a0Deg + (a1Deg - a0Deg) * i / steps) * 3.14159265f / 180.0f;
        float curX = cxn + rn * std::cos(ang);
        float curY = cyn + rn * std::sin(ang);
        drawDDA(prevX, prevY, curX, curY);
        prevX = curX;
        prevY = curY;
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.0f, 0.0f, 0.0f);

    // 1. Solid black tires (Midpoint Circle across inner-to-outer rim)
    glPointSize(4.0f);
    drawThickTireMidpoint(-0.54f, -0.34f, 0.275f, 0.345f); // Rear tire
    drawThickTireMidpoint( 0.56f, -0.34f, 0.275f, 0.345f); // Front tire

    // 2. Main frame (BLA)
    glPointSize(16.0f);
    drawBLA(-0.54f, -0.34f,  0.00f, -0.34f); // chainstay
    drawBLA(-0.54f, -0.34f, -0.34f,  0.34f); // seatstay
    drawBLA(-0.34f,  0.34f,  0.00f, -0.34f); // seat tube
    drawBLA(-0.34f,  0.34f,  0.40f,  0.34f); // top tube
    drawBLA( 0.00f, -0.34f,  0.40f,  0.34f); // down tube

    // 3. Seat post, saddle, fork, and connected drop handlebar (DDA)
    drawDDA(-0.34f, 0.34f, -0.39f, 0.56f); // seat post
    drawDDA( 0.40f, 0.34f,  0.56f, -0.34f); // front fork
    drawDDA( 0.40f, 0.34f,  0.40f,  0.48f); // stem connected to head tube

    glPointSize(22.0f);
    drawDDA(-0.52f, 0.62f, -0.24f, 0.52f); // saddle
    drawDDA( 0.24f, 0.62f,  0.40f, 0.62f); // top handlebar bar
    drawArcDDA(0.40f, 0.48f, 0.14f, 90.0f, 0.0f); // smooth bend from top bar to right drop
    drawDDA( 0.54f, 0.48f,  0.54f, 0.43f); // short drop tip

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
    glutInitWindowSize(900, 600);
    glutCreateWindow("Bicycle - Midpoint Circle, BLA & DDA");

    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMainLoop();
    return 0;
}
