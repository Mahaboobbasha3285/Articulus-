#include "MyCanvas.h"

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    MyCanvas* canvas = new MyCanvas();
    canvas->create(600, 600, "Articulus - Circle Assignment");
    glutMainLoop();
    return 0;
}
