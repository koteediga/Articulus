// Pure geometry in grid units (one unit = one grid spacing). No drawing code here.
#pragma once
#include <vector>

struct Point { double x, y; };
struct Ellipse { Point centre; double a, b, angle; };

//! Grid points (within size x size) that best represent the circle.
std::vector<Point> rasterizeCircle(Point centre, double radius, int size);
double distance(Point p, Point q);
//! Least-squares fits. Return false if the points do not determine the shape.
bool fitCircle(const std::vector<Point>& points, Ellipse& out);
bool fitEllipse(const std::vector<Point>& points, Ellipse& out);
