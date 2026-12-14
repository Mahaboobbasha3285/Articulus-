#include "MyCanvas.h"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <vector>

namespace
{
    const int GRID_COLUMNS = 20;
    const int GRID_ROWS = 20;
    const double GRID_MARGIN = 35.0;

    bool solve3x3(double matrix[3][4], double solution[3])
    {
        double largestEntry = 0.0;
        for (int row = 0; row < 3; ++row)
            for (int col = 0; col < 3; ++col)
                if (std::fabs(matrix[row][col]) > largestEntry)
                    largestEntry = std::fabs(matrix[row][col]);

        if (largestEntry == 0.0)
            return false;

        for (int pivot = 0; pivot < 3; ++pivot)
        {
            int bestRow = pivot;
            double bestValue = std::fabs(matrix[pivot][pivot]);
            for (int row = pivot + 1; row < 3; ++row)
            {
                const double value = std::fabs(matrix[row][pivot]);
                if (value > bestValue)
                {
                    bestValue = value;
                    bestRow = row;
                }
            }

            if (bestValue <= largestEntry * 1.0e-10)
                return false;

            if (bestRow != pivot)
            {
                for (int col = pivot; col < 4; ++col)
                {
                    const double temp = matrix[pivot][col];
                    matrix[pivot][col] = matrix[bestRow][col];
                    matrix[bestRow][col] = temp;
                }
            }

            for (int row = pivot + 1; row < 3; ++row)
            {
                const double factor = matrix[row][pivot] / matrix[pivot][pivot];
                for (int col = pivot; col < 4; ++col)
                    matrix[row][col] -= factor * matrix[pivot][col];
            }
        }

        for (int row = 2; row >= 0; --row)
        {
            double value = matrix[row][3];
            for (int col = row + 1; col < 3; ++col)
                value -= matrix[row][col] * solution[col];

            if (std::fabs(matrix[row][row]) <= largestEntry * 1.0e-10)
                return false;

            solution[row] = value / matrix[row][row];
        }
        return true;
    }

    bool finiteNumber(double value)
    {
        return value == value && value <= 1.0e100 && value >= -1.0e100;
    }
}

MyCanvas::MyCanvas()
    : _columns(GRID_COLUMNS)
    , _rows(GRID_ROWS)
    , _margin(GRID_MARGIN)
    , _gridSpacingX(0.0)
    , _gridSpacingY(0.0)
    , _hasFit(false)
    , _fitCenterX(0.0)
    , _fitCenterY(0.0)
    , _fitRadius(0.0)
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

int MyCanvas::findNearestGridPoint(int x, int y, double maxDistance) const
{
    int bestIndex = -1;
    double bestDistanceSquared = maxDistance * maxDistance;

    for (std::size_t i = 0; i < _grid.size(); ++i)
    {
        const double dx = _grid[i].x - x;
        const double dy = _grid[i].y - y;
        const double distanceSquared = dx * dx + dy * dy;

        if (distanceSquared <= bestDistanceSquared)
        {
            bestDistanceSquared = distanceSquared;
            bestIndex = static_cast<int>(i);
        }
    }
    return bestIndex;
}

void MyCanvas::display()
{
    if (_grid.empty() && _width > 0 && _height > 0)
        rebuildGrid();
    clear();
    drawGrid();

    if (_hasFit)
    {
        glLineWidth(2.5f);
        drawCircle(static_cast<GLint>(_fitCenterX), static_cast<GLint>(_fitCenterY),
                   static_cast<GLuint>(std::floor(_fitRadius + 0.5)),
                   220, 55, 45);
        glLineWidth(1.3f);
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        const double spacing = (_gridSpacingX < _gridSpacingY)
            ? _gridSpacingX : _gridSpacingY;
        const int index = findNearestGridPoint(x, y, spacing * 0.42);

        if (index >= 0)
        {
            _grid[index].selected = !_grid[index].selected;
            _hasFit = false;
        }
    }
    refresh();
}

void MyCanvas::onMouseMotion(int, int)
{
}

bool MyCanvas::fitBestCircle(double& centerX, double& centerY, double& radius) const
{
    std::vector<GridPoint> points;
    for (std::size_t i = 0; i < _grid.size(); ++i)
        if (_grid[i].selected)
            points.push_back(_grid[i]);

    if (points.size() < 3)
    {
        std::cout << "Select at least three points." << std::endl;
        return false;
    }

    std::vector<GridPoint> uniquePoints;
    for (std::size_t i = 0; i < points.size(); ++i)
    {
        bool duplicate = false;
        for (std::size_t j = 0; j < uniquePoints.size(); ++j)
        {
            const double dx = points[i].x - uniquePoints[j].x;
            const double dy = points[i].y - uniquePoints[j].y;
            if (dx * dx + dy * dy < 1.0e-12)
            {
                duplicate = true;
                break;
            }
        }
        if (!duplicate)
            uniquePoints.push_back(points[i]);
    }

    if (uniquePoints.size() < 3)
    {
        std::cout << "At least three distinct points are required." << std::endl;
        return false;
    }

    // Center and scale the points before building the equations.
    double meanX = 0.0;
    double meanY = 0.0;
    for (std::size_t i = 0; i < uniquePoints.size(); ++i)
    {
        meanX += uniquePoints[i].x;
        meanY += uniquePoints[i].y;
    }
    meanX /= uniquePoints.size();
    meanY /= uniquePoints.size();

    double scale = 0.0;
    for (std::size_t i = 0; i < uniquePoints.size(); ++i)
    {
        const double dx = std::fabs(uniquePoints[i].x - meanX);
        const double dy = std::fabs(uniquePoints[i].y - meanY);
        if (dx > scale) scale = dx;
        if (dy > scale) scale = dy;
    }
    if (scale <= 1.0e-12)
        return false;

    // Reject points that are on, or very close to, a straight line.
    double covarianceXX = 0.0;
    double covarianceXY = 0.0;
    double covarianceYY = 0.0;
    for (std::size_t i = 0; i < uniquePoints.size(); ++i)
    {
        const double u = (uniquePoints[i].x - meanX) / scale;
        const double v = (uniquePoints[i].y - meanY) / scale;
        covarianceXX += u * u;
        covarianceXY += u * v;
        covarianceYY += v * v;
    }
    const double covarianceTrace = covarianceXX + covarianceYY;
    const double covarianceDeterminant =
        covarianceXX * covarianceYY - covarianceXY * covarianceXY;
    const double discriminant = std::sqrt(
        (covarianceXX - covarianceYY) * (covarianceXX - covarianceYY) +
        4.0 * covarianceXY * covarianceXY);
    const double largestEigenvalue = (covarianceTrace + discriminant) / 2.0;

    if (!finiteNumber(covarianceDeterminant) ||
        !finiteNumber(largestEigenvalue) || largestEigenvalue <= 1.0e-12 ||
        covarianceDeterminant <= largestEigenvalue * largestEigenvalue * 1.0e-8)
    {
        std::cout << "The selected points are collinear or too nearly collinear for a stable circle fit."
                  << std::endl;
        return false;
    }

    // Fit u*u + v*v + a*u + b*v + c = 0.
    double sUU = 0.0, sUV = 0.0, sU = 0.0;
    double sVV = 0.0, sV = 0.0, sOne = static_cast<double>(uniquePoints.size());
    double rhsU = 0.0, rhsV = 0.0, rhsOne = 0.0;

    for (std::size_t i = 0; i < uniquePoints.size(); ++i)
    {
        const double u = (uniquePoints[i].x - meanX) / scale;
        const double v = (uniquePoints[i].y - meanY) / scale;
        const double q = -(u * u + v * v);

        sUU += u * u;
        sUV += u * v;
        sU += u;
        sVV += v * v;
        sV += v;
        rhsU += u * q;
        rhsV += v * q;
        rhsOne += q;
    }

    double matrix[3][4] = {
        { sUU, sUV, sU, rhsU },
        { sUV, sVV, sV, rhsV },
        { sU,  sV,  sOne, rhsOne }
    };
    double solution[3] = { 0.0, 0.0, 0.0 };

    if (!solve3x3(matrix, solution))
    {
        std::cout << "The selected points are collinear or numerically unstable." << std::endl;
        return false;
    }

    const double a = solution[0];
    const double b = solution[1];
    const double c = solution[2];
    const double radiusSquared = (a * a + b * b) / 4.0 - c;

    if (!finiteNumber(a) || !finiteNumber(b) || !finiteNumber(c) ||
        !finiteNumber(radiusSquared) || radiusSquared <= 0.0)
    {
        std::cout << "The selected points do not produce a valid circle." << std::endl;
        return false;
    }

    centerX = meanX - (a * scale) / 2.0;
    centerY = meanY - (b * scale) / 2.0;
    radius = scale * std::sqrt(radiusSquared);

    if (!finiteNumber(centerX) || !finiteNumber(centerY) ||
        !finiteNumber(radius) || radius <= 0.0)
        return false;

    return true;
}

void MyCanvas::onKeyboard(unsigned char key, int, int)
{
    if (key == 27)
    {
        std::exit(0);
    }
    else if (key == 'g' || key == 'G')
    {
        double cx = 0.0, cy = 0.0, r = 0.0;
        if (fitBestCircle(cx, cy, r))
        {
            _fitCenterX = cx;
            _fitCenterY = cy;
            _fitRadius = r;
            _hasFit = true;
            std::cout << "Best-fit circle: center=(" << cx << ", " << cy
                      << "), radius=" << r << std::endl;
        }
        else
        {
            _hasFit = false;
        }
    }
    else if (key == 'c' || key == 'C')
    {
        for (std::size_t i = 0; i < _grid.size(); ++i)
            _grid[i].selected = false;
        _hasFit = false;
        std::cout << "Grid selection and fitted circle cleared." << std::endl;
    }
    refresh();
}

void MyCanvas::reshape(GLuint width, GLuint height)
{
    Canvas::reshape(width, height);
    rebuildGrid();
    _hasFit = false;
}
