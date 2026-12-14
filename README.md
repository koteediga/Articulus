# C++ Assignment

Candidate: Ediga Koteswararao

Also builds without opening Visual Studio: run build.bat (needs the MSVC C++ tools). See the Documentation folder for algorithms and testing.

Open `Assignment.sln`. Project **Assignment** is Problem 1; **BestFit** is Problem 2 and the
extra credit (right-click it, Set as StartUp Project). Build Win32.

- Problem 1: press, drag, release. Esc quits.
- Problem 2: click to toggle, G circle, E ellipse, C clear, Esc quits.

## Design
`Canvas` (window and drawing) -> `GridCanvas` (grid, coordinate mapping) -> `MyCanvas` /
`FitCanvas`. `Geometry` holds the algorithms in grid units and has no OpenGL code.

## Algorithms
- **Nearest points:** scan columns where the circle is flat and rows where it is steep, taking
  the grid point closest to each crossing along that line. O(grid width).
- **Inner/outer circles:** min and max distance from the drawn centre to a highlighted point.
- **Circle fit:** linear least squares on x²+y²+Ax+By+C=0, mean-centred.
- **Ellipse fit:** linear least squares on the general conic with A+C=1; results with
  4AC-B² <= 0 are rejected. Axes and angle come from the eigenvalues of the quadratic part.
- Both fits share one solver (Gauss-Jordan, partial pivoting).

## Limitations
Fits minimise algebraic, not geometric, error. The ellipse fit can reject noisy point sets
even though some ellipse would pass near them.
