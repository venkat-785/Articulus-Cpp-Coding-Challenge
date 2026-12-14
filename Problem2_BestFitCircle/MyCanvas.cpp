
#include "MyCanvas.h"
#include <iostream>
#include <cstdlib>
#include <cmath>

const int GRID_SIZE = 20;
const int GRID_SPACING = 20;
const int GRID_START = 10;

MyCanvas::MyCanvas()
    : _fitDefined(false),
      _fitCenterX(0),
      _fitCenterY(0),
      _fitRadius(0)
{
    // Create the 400 grid points.
    for (int row = 0; row < GRID_SIZE; row++)
    {
        for (int col = 0; col < GRID_SIZE; col++)
        {
            GridPoint point;

            point.x = GRID_START + col * GRID_SPACING;
            point.y = GRID_START + row * GRID_SPACING;
            point.selected = false;

            _gridPoints.push_back(point);
        }
    }
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::display()
{
    clear();

    // Draw the grid points.
    for (size_t i = 0; i < _gridPoints.size(); i++)
    {
        int x = _gridPoints[i].x;
        int y = _gridPoints[i].y;

        if (_gridPoints[i].selected)
        {
            drawPoint(x, y, 0, 0, 255);
        }
        else
        {
            drawPoint(x, y, 127, 127, 127);
        }
    }

    // Draw the calculated best-fit circle.
    if (_fitDefined)
    {
        drawCircle(
            static_cast<int>(_fitCenterX),
            static_cast<int>(_fitCenterY),
            static_cast<unsigned int>(_fitRadius),
            0, 0, 255
        );
    }

    swapBuffers();
}

int MyCanvas::findNearestGridPoint(int x, int y)
{
    int nearestIndex = -1;
    double minimumDistance = 1000000.0;

    for (size_t i = 0; i < _gridPoints.size(); i++)
    {
        int dx = x - _gridPoints[i].x;
        int dy = y - _gridPoints[i].y;

        double distance = std::sqrt(dx * dx + dy * dy);

        if (distance < minimumDistance)
        {
            minimumDistance = distance;
            nearestIndex = static_cast<int>(i);
        }
    }

    // Accept clicks only near a grid point.
    if (minimumDistance <= GRID_SPACING / 2.0)
    {
        return nearestIndex;
    }

    return -1;
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN)
        return;

    int index = findNearestGridPoint(x, y);

    if (index != -1)
    {
        // Toggle point selection.
        _gridPoints[index].selected =
            !_gridPoints[index].selected;

        // A changed selection invalidates the previous fit.
        _fitDefined = false;
    }

    refresh();
}

void MyCanvas::onMouseMotion(int, int)
{
    // Mouse dragging is not required for Problem 2.
}

bool MyCanvas::calculateBestFitCircle()
{
    double n = 0;

    double sx = 0, sy = 0;
    double sxx = 0, syy = 0, sxy = 0;

    double sxxx = 0, syyy = 0;
    double sxxy = 0, sxyy = 0;

    // Collect selected points.
    for (size_t i = 0; i < _gridPoints.size(); i++)
    {
        if (!_gridPoints[i].selected)
            continue;

        double x = _gridPoints[i].x;
        double y = _gridPoints[i].y;

        double xx = x * x;
        double yy = y * y;

        n++;

        sx += x;
        sy += y;

        sxx += xx;
        syy += yy;
        sxy += x * y;

        sxxx += xx * x;
        syyy += yy * y;

        sxxy += xx * y;
        sxyy += x * yy;
    }

    if (n < 3)
    {
        _fitDefined = false;
        std::cout << "Select at least 3 points." << std::endl;
        return false;
    }

    // Normal equations for:
    // x*x + y*y + A*x + B*y + C = 0

    double a[3][4] =
    {
        { n,   sx,  sy,  -(sxx + syy) },
        { sx,  sxx, sxy, -(sxxx + sxyy) },
        { sy,  sxy, syy, -(sxxy + syyy) }
    };

    // Gaussian elimination with partial pivoting.
    for (int i = 0; i < 3; i++)
    {
        int pivot = i;

        for (int j = i + 1; j < 3; j++)
        {
            if (std::abs(a[j][i]) > std::abs(a[pivot][i]))
                pivot = j;
        }

        if (std::abs(a[pivot][i]) < 1e-10)
        {
            _fitDefined = false;
            std::cout
                << "Cannot fit a circle: points are degenerate."
                << std::endl;
            return false;
        }

        // Swap rows.
        for (int j = i; j < 4; j++)
        {
            double temp = a[i][j];
            a[i][j] = a[pivot][j];
            a[pivot][j] = temp;
        }

        // Normalize pivot row.
        double divisor = a[i][i];

        for (int j = i; j < 4; j++)
            a[i][j] /= divisor;

        // Eliminate other rows.
        for (int k = 0; k < 3; k++)
        {
            if (k == i)
                continue;

            double factor = a[k][i];

            for (int j = i; j < 4; j++)
                a[k][j] -= factor * a[i][j];
        }
    }

    double C = a[0][3];
    double A = a[1][3];
    double B = a[2][3];

    // Calculate circle centre.
    _fitCenterX = -A / 2.0;
    _fitCenterY = -B / 2.0;

    // Calculate radius.
    double radiusSquared =
        (_fitCenterX * _fitCenterX) +
        (_fitCenterY * _fitCenterY) - C;

    if (radiusSquared <= 0)
    {
        _fitDefined = false;
        std::cout << "Invalid fitted radius." << std::endl;
        return false;
    }

    _fitRadius = std::sqrt(radiusSquared);
    _fitDefined = true;

    std::cout << "\nBest-fit circle calculated!" << std::endl;
    std::cout << "Center X: " << _fitCenterX << std::endl;
    std::cout << "Center Y: " << _fitCenterY << std::endl;
    std::cout << "Radius: " << _fitRadius << std::endl;

    return true;
}

void MyCanvas::onKeyboard(unsigned char key, int, int)
{
    switch (key)
    {
    case 27: // ESC
        exit(0);
        break;

    case 'c':
    case 'C':
        // Clear all selected points and fitted circle.
        for (size_t i = 0; i < _gridPoints.size(); i++)
        {
            _gridPoints[i].selected = false;
        }

        _fitDefined = false;

        std::cout << "Selection cleared." << std::endl;
        refresh();
        break;

    case 'g':
    case 'G':
        // Calculate the best-fit circle.
        calculateBestFitCircle();
        refresh();
        break;
    }
}
