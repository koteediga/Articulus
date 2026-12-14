#include "Geometry.h"
#include <algorithm>
#include <cmath>

double distance(Point p, Point q) { return std::sqrt((p.x - q.x) * (p.x - q.x) + (p.y - q.y) * (p.y - q.y)); }

std::vector<Point> rasterizeCircle(Point centre, double radius, int size)
{
    std::vector<bool> chosen(size * size, false);
    std::vector<Point> result;
    auto add = [&](int x, int y) {
        if (x < 0 || y < 0 || x >= size || y >= size || chosen[y * size + x]) return;
        chosen[y * size + x] = true;
        result.push_back({ double(x), double(y) });
    };
    // Scan columns where the circle is flat and rows where it is steep.
    const double limit = radius * std::sqrt(0.5) + 0.5;
    for (int i = 0; i < size; ++i) {
        for (int axis = 0; axis < 2; ++axis) {
            const double d = i - (axis ? centre.x : centre.y);
            if (std::fabs(d) > std::min(limit, radius)) continue;
            const double half = std::sqrt(radius * radius - d * d);
            for (int sign = -1; sign <= 1; sign += 2) {
                const int j = int(std::floor((axis ? centre.y : centre.x) + sign * half + 0.5));
                if (axis) add(i, j); else add(j, i);
            }
        }
    }
    // A tiny circle can fall between scan lines.
    if (result.empty() && radius > 0)
        add(int(std::floor(centre.x + 0.5)), int(std::floor(centre.y + 0.5)));
    return result;
}

namespace {
const int MAX_TERMS = 5;

// Linear least squares: accumulate normal equations, then Gauss-Jordan with pivoting.
class LeastSquares {
public:
    explicit LeastSquares(int terms) : n(terms), m() {}
    void add(const double* row, double value) {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) m[i][j] += row[i] * row[j];
            m[i][n] += row[i] * value;
        }
    }
    bool solve(double* x) {
        for (int k = 0; k < n; ++k) {
            int p = k;
            for (int i = k + 1; i < n; ++i)
                if (std::fabs(m[i][k]) > std::fabs(m[p][k])) p = i;
            if (std::fabs(m[p][k]) < 1e-8) return false;   // degenerate input
            std::swap_ranges(m[k], m[k] + n + 1, m[p]);
            for (int i = 0; i < n; ++i) {
                if (i == k) continue;
                const double f = m[i][k] / m[k][k];
                for (int j = k; j <= n; ++j) m[i][j] -= f * m[k][j];
            }
        }
        for (int i = 0; i < n; ++i) x[i] = m[i][n] / m[i][i];
        return true;
    }
private:
    int n;
    double m[MAX_TERMS][MAX_TERMS + 1];
};

Point mean(const std::vector<Point>& points) {
    Point m = { 0, 0 };
    for (const Point& p : points) { m.x += p.x / points.size(); m.y += p.y / points.size(); }
    return m;
}
}

// x^2 + y^2 + Ax + By + C = 0, centred on the mean for stability.
bool fitCircle(const std::vector<Point>& points, Ellipse& out)
{
    if (points.size() < 3) return false;
    const Point m = mean(points);
    LeastSquares system(3);
    for (const Point& p : points) {
        const double x = p.x - m.x, y = p.y - m.y;
        const double row[] = { x, y, 1 };
        system.add(row, -(x * x + y * y));
    }
    double s[3];
    if (!system.solve(s)) return false;
    const double r2 = (s[0] * s[0] + s[1] * s[1]) / 4 - s[2];
    if (!(r2 > 0 && r2 < 1e6)) return false;
    out = { { m.x - s[0] / 2, m.y - s[1] / 2 }, std::sqrt(r2), std::sqrt(r2), 0 };
    return true;
}

// Ax^2 + Bxy + Cy^2 + Dx + Ey + F = 0 with A + C = 1 (rotation invariant).
bool fitEllipse(const std::vector<Point>& points, Ellipse& out)
{
    if (points.size() < 5) return false;
    const Point m = mean(points);
    LeastSquares system(5);
    for (const Point& p : points) {
        const double x = p.x - m.x, y = p.y - m.y;
        const double row[] = { x * x - y * y, x * y, x, y, 1 };
        system.add(row, -y * y);
    }
    double s[5];
    if (!system.solve(s)) return false;
    const double A = s[0], B = s[1], C = 1 - A, D = s[2], E = s[3], F = s[4];
    const double det = 4 * A * C - B * B;
    if (det <= 1e-8) return false;                          // parabola or hyperbola
    const double x0 = (B * E - 2 * C * D) / det, y0 = (B * D - 2 * A * E) / det;
    const double k = -(F + (D * x0 + E * y0) / 2);
    const double root = std::sqrt((A - C) * (A - C) + B * B);
    const double low = (A + C - root) / 2, high = (A + C + root) / 2;
    if (!(k > 0 && low > 0 && k / low < 1e6)) return false;
    const double halfTurn = 2 * std::atan(1.0);
    out = { { m.x + x0, m.y + y0 }, std::sqrt(k / low), std::sqrt(k / high),
            0.5 * std::atan2(B, A - C) + halfTurn };
    return true;
}
