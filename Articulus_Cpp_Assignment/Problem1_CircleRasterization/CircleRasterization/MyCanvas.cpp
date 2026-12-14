#include "MyCanvas.h"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>

namespace
{
    const int GRID_COLUMNS = 20;
    const int GRID_ROWS = 20;
    const double GRID_MARGIN = 35.0;
    const double PI = 3.14159265358979323846;
}

MyCanvas::MyCanvas()
    : _columns(GRID_COLUMNS)
    , _rows(GRID_ROWS)
    , _margin(GRID_MARGIN)
    , _gridSpacingX(0.0)
    , _gridSpacingY(0.0)
    , _dragging(false)
    , _hasCircle(false)
    , _centerX(0.0)
    , _centerY(0.0)
    , _radius(0.0)
    , _innerRadius(0.0)
    , _outerRadius(0.0)
{
    rebuildGrid();
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::rebuildGrid()
{
    _grid.clear();
    if (_width <= 2.0 * _margin || _height <= 2.0 * _margin)
        return;

    _gridSpacingX = (_width - 2.0 * _margin) / (_columns - 1);
    _gridSpacingY = (_height - 2.0 * _margin) / (_rows - 1);

    for (int row = 0; row < _rows; ++row)
    {
        for (int column = 0; column < _columns; ++column)
        {
            GridPoint point;
            point.x = _margin + column * _gridSpacingX;
            point.y = _margin + row * _gridSpacingY;
            point.selected = false;
            _grid.push_back(point);
        }
    }
}

void MyCanvas::drawGrid()
{
    for (std::size_t i = 0; i < _grid.size(); ++i)
    {
        if (_grid[i].selected)
            drawPoint(static_cast<GLint>(_grid[i].x), static_cast<GLint>(_grid[i].y), 30, 90, 220);
        else
            drawPoint(static_cast<GLint>(_grid[i].x), static_cast<GLint>(_grid[i].y), 150, 150, 150);
    }
}

void MyCanvas::display()
{
    if (_grid.empty() && _width > 0 && _height > 0)
        rebuildGrid();
    clear();
    drawGrid();

    if (_hasCircle)
    {
        glLineWidth(3.0f);
        drawCircle(static_cast<GLint>(_centerX), static_cast<GLint>(_centerY),
                   static_cast<GLuint>(std::floor(_radius + 0.5)),
                   20, 80, 220);

        if (!_dragging && !_grid.empty())
        {
            glLineWidth(1.2f);
            drawCircle(static_cast<GLint>(_centerX), static_cast<GLint>(_centerY),
                       static_cast<GLuint>(std::floor(_innerRadius + 0.5)),
                       220, 50, 50);
            drawCircle(static_cast<GLint>(_centerX), static_cast<GLint>(_centerY),
                       static_cast<GLuint>(std::floor(_outerRadius + 0.5)),
                       220, 50, 50);
        }
        glLineWidth(1.3f);
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON)
        return;

    if (state == GLUT_DOWN)
    {
        for (std::size_t i = 0; i < _grid.size(); ++i)
            _grid[i].selected = false;

        _centerX = x;
        _centerY = y;
        _radius = 0.0;
        _innerRadius = 0.0;
        _outerRadius = 0.0;
        _dragging = true;
        _hasCircle = true;
    }
    else if (state == GLUT_UP && _dragging)
    {
        onMouseMotion(x, y);
        _dragging = false;
        rasterizeCircle();
    }

    refresh();
}

void MyCanvas::onMouseMotion(int x, int y)
{
    if (!_dragging)
        return;

    const double dx = static_cast<double>(x) - _centerX;
    const double dy = static_cast<double>(y) - _centerY;
    _radius = std::sqrt(dx * dx + dy * dy);
    refresh();
}

void MyCanvas::rasterizeCircle()
{
    if (_grid.empty())
        return;

    const double spacing = (_gridSpacingX < _gridSpacingY)
        ? _gridSpacingX : _gridSpacingY;
    const double tolerance = spacing * 0.55;
    double minDistance = std::numeric_limits<double>::max();
    double maxDistance = 0.0;
    int selectedCount = 0;
    int nearestIndex = -1;
    double nearestError = std::numeric_limits<double>::max();

    for (std::size_t i = 0; i < _grid.size(); ++i)
    {
        const double dx = _grid[i].x - _centerX;
        const double dy = _grid[i].y - _centerY;
        const double distance = std::sqrt(dx * dx + dy * dy);
        const double error = std::fabs(distance - _radius);

        if (error < nearestError)
        {
            nearestError = error;
            nearestIndex = static_cast<int>(i);
        }

        if (error <= tolerance)
        {
            _grid[i].selected = true;
            ++selectedCount;
            if (distance < minDistance) minDistance = distance;
            if (distance > maxDistance) maxDistance = distance;
        }
    }

    // If no point is close enough, select the nearest one.
    if (selectedCount == 0 && nearestIndex >= 0)
    {
        _grid[nearestIndex].selected = true;
        const double dx = _grid[nearestIndex].x - _centerX;
        const double dy = _grid[nearestIndex].y - _centerY;
        minDistance = maxDistance = std::sqrt(dx * dx + dy * dy);
        selectedCount = 1;
    }

    if (selectedCount > 0)
    {
        _innerRadius = minDistance;
        _outerRadius = maxDistance;
    }
    else
    {
        _innerRadius = 0.0;
        _outerRadius = 0.0;
    }

    std::cout << "Circle rasterization complete. Selected grid points: "
              << selectedCount << std::endl;
}

void MyCanvas::onKeyboard(unsigned char key, int, int)
{
    if (key == 27)
        std::exit(0);
    refresh();
}

void MyCanvas::reshape(GLuint width, GLuint height)
{
    Canvas::reshape(width, height);

    // Clear the old result because the grid has changed.
    _dragging = false;
    _hasCircle = false;
    _centerX = 0.0;
    _centerY = 0.0;
    _radius = 0.0;
    _innerRadius = 0.0;
    _outerRadius = 0.0;
    rebuildGrid();
    refresh();
}
