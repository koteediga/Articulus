#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include "Geometry.h"

//! Shared 20x20 grid: owns selection state and maps grid space <-> canvas space.
class GridCanvas : public Canvas
{
public:
    void onKeyboard(unsigned char key, int x, int y) override;
protected:
    static const int SIZE = 20;
    GridCanvas();
    void clearGrid();
    void drawGrid();
    void drawShape(const Ellipse& shape, Color color, float width);
    double cell() const;              //!< pixels per grid unit
    Point toGrid(int x, int y) const;
    Point toCanvas(Point p) const;
    bool selected[SIZE][SIZE];
};

//! Problem 1: drag a circle and rasterize it.
class MyCanvas : public GridCanvas
{
public:
    MyCanvas();
    void display() override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;
private:
    Point centre;
    double radius, inner, outer;
    bool dragging, finished;
};

//! Problem 2: toggle points, then fit a circle (G) or an ellipse (E).
class FitCanvas : public GridCanvas
{
public:
    FitCanvas();
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
private:
    Ellipse shape;
    bool hasShape;
};

#endif // MyCanvas_h
