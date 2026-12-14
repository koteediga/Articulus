#include "MyCanvas.h"

namespace {
const GLuint WINDOW_SIZE = 600;
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
#ifdef BESTFIT
    (new FitCanvas())->create(WINDOW_SIZE, WINDOW_SIZE, "Problem 2 - Best Fit");
#else
    (new MyCanvas())->create(WINDOW_SIZE, WINDOW_SIZE, "Problem 1 - Circle Rasterization");
#endif
    glutMainLoop();
    return 0;
}
