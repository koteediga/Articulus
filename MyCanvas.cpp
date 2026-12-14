#include "MyCanvas.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>

namespace {
const Color GRAY = { 160, 160, 160 }, BLUE = { 0, 0, 255 }, RED = { 255, 0, 0 };
const float THICK = 4.0f, THIN = 1.0f;
const unsigned char ESCAPE = 27;
}

GridCanvas::GridCanvas() { clearGrid(); }

void GridCanvas::clearGrid() { std::fill(&selected[0][0], &selected[0][0] + SIZE * SIZE, false); }

double GridCanvas::cell() const { return std::min(_width, _height) / double(SIZE + 1); }

Point GridCanvas::toCanvas(Point p) const
{
    const double half = (SIZE - 1) / 2.0;
    return { _width / 2.0 + (p.x - half) * cell(), _height / 2.0 + (p.y - half) * cell() };
}

Point GridCanvas::toGrid(int x, int y) const
{
    const Point origin = toCanvas({ 0, 0 });
    return { (x - origin.x) / cell(), (y - origin.y) / cell() };
}

void GridCanvas::drawGrid()
{
    for (int row = 0; row < SIZE; ++row) {
        for (int col = 0; col < SIZE; ++col) {
            const Point p = toCanvas({ double(col), double(row) });
            const Color c = selected[row][col] ? BLUE : GRAY;
            drawPoint(GLint(p.x), GLint(p.y), c.red, c.green, c.blue);
        }
    }
}

void GridCanvas::drawShape(const Ellipse& s, Color color, float width)
{
    const Point c = toCanvas(s.centre);
    drawEllipse(c.x, c.y, s.a * cell(), s.b * cell(), s.angle, color, width);
}

void GridCanvas::onKeyboard(unsigned char key, int, int)
{
    if (key == ESCAPE) std::exit(0);
}

MyCanvas::MyCanvas() : centre(), radius(0), inner(0), outer(0), dragging(false), finished(false) {}

void MyCanvas::display()
{
    clear();
    drawGrid();
    if (dragging || finished) drawShape({ centre, radius, radius, 0 }, BLUE, THICK);
    if (finished && outer > 0) {
        drawShape({ centre, inner, inner, 0 }, RED, THIN);
        drawShape({ centre, outer, outer, 0 }, RED, THIN);
    }
    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON) return;
    if (state == GLUT_DOWN) {
        clearGrid();
        centre = toGrid(x, y);          // exact position, no snapping
        radius = 0;
        dragging = true;
        finished = false;
    } else if (dragging) {
        radius = distance(centre, toGrid(x, y));
        dragging = false;
        finished = true;
        inner = SIZE * SIZE;
        outer = 0;
        for (const Point& p : rasterizeCircle(centre, radius, SIZE)) {
            selected[int(p.y)][int(p.x)] = true;
            inner = std::min(inner, distance(centre, p));
            outer = std::max(outer, distance(centre, p));
        }
    }
    refresh();
}

void MyCanvas::onMouseMotion(int x, int y)
{
    if (!dragging) return;
    radius = distance(centre, toGrid(x, y));
    refresh();
}

FitCanvas::FitCanvas() : shape(), hasShape(false) {}

void FitCanvas::display()
{
    clear();
    drawGrid();
    if (hasShape) drawShape(shape, BLUE, THICK);
    swapBuffers();
}

void FitCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) return;
    const Point p = toGrid(x, y);
    const int col = int(std::floor(p.x + 0.5)), row = int(std::floor(p.y + 0.5));
    if (col < 0 || row < 0 || col >= SIZE || row >= SIZE) return;
    if (distance(p, { double(col), double(row) }) > 0.4) return;
    selected[row][col] = !selected[row][col];
    hasShape = false;                   // previous fit is stale
    refresh();
}

void FitCanvas::onKeyboard(unsigned char key, int x, int y)
{
    std::vector<Point> points;
    for (int row = 0; row < SIZE; ++row)
        for (int col = 0; col < SIZE; ++col)
            if (selected[row][col]) points.push_back({ double(col), double(row) });

    if (key == 'g' || key == 'G') {
        hasShape = fitCircle(points, shape);
        if (!hasShape) std::cout << "Need 3+ points that are not in a line" << std::endl;
    } else if (key == 'e' || key == 'E') {
        hasShape = fitEllipse(points, shape);
        if (!hasShape) std::cout << "Need 5+ points that define an ellipse" << std::endl;
    } else if (key == 'c' || key == 'C') {
        clearGrid();
        hasShape = false;
    }
    GridCanvas::onKeyboard(key, x, y);
    refresh();
}
