#ifndef MYCANVAS_H
#define MYCANVAS_H

#include "Canvas.h"
#include <vector>

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();

    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;
    void reshape(GLuint width, GLuint height) override;

private:
    struct GridPoint
    {
        double x;
        double y;
        bool selected;
    };

    void rebuildGrid();
    int findNearestGridPoint(int x, int y, double maxDistance) const;
    void drawGrid();
    bool fitBestCircle(double& centerX, double& centerY, double& radius) const;

    std::vector<GridPoint> _grid;
    int _columns;
    int _rows;
    double _margin;
    double _gridSpacingX;
    double _gridSpacingY;
    bool _hasFit;
    double _fitCenterX;
    double _fitCenterY;
    double _fitRadius;
};

#endif
