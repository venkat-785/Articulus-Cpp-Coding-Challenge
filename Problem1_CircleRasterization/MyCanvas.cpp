
#include "MyCanvas.h"
#include <iostream>
#include <cstdlib>
#include <cmath>

const int GRID_SIZE = 20;
const int GRID_SPACING = 20;
const int GRID_START = 10;

MyCanvas::MyCanvas()
    : _isDragging(false),
      _circleDefined(false),
      _startX(0),
      _startY(0),
      _currentX(0),
      _currentY(0)
{
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::display()
{
    clear();

    int radius = 0;

    if (_circleDefined)
    {
        int dx = _currentX - _startX;
        int dy = _currentY - _startY;

        radius = static_cast<int>(
            std::sqrt(dx * dx + dy * dy)
        );
    }

 
    for (int row = 0; row < GRID_SIZE; row++)
    {
        for (int col = 0; col < GRID_SIZE; col++)
        {
            int x = GRID_START + col * GRID_SPACING;
            int y = GRID_START + row * GRID_SPACING;

            if (_circleDefined)
            {
                int dx = x - _startX;
                int dy = y - _startY;

                double distance = std::sqrt(dx * dx + dy * dy);

                if (std::abs(distance - radius) <= GRID_SPACING / 2.0)
                    drawPoint(x, y, 0, 0, 255);
                else
                    drawPoint(x, y, 127, 127, 127);
            }
            else
            {
                drawPoint(x, y, 127, 127, 127);
            }
        }
    }

    
    if (_circleDefined)
    {
        unsigned int innerRadius =
            (radius > GRID_SPACING / 2)
            ? radius - GRID_SPACING / 2
            : 0;

        drawCircle(_startX, _startY,
                   radius + GRID_SPACING / 2,
                   255, 0, 0);

        drawCircle(_startX, _startY,
                   innerRadius,
                   255, 0, 0);

        drawCircle(_startX, _startY,
                   radius,
                   0, 0, 255);
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON)
        return;

    if (state == GLUT_DOWN)
    {
        _startX = x;
        _startY = y;

        _currentX = x;
        _currentY = y;

        _isDragging = true;
        _circleDefined = true;
    }
    else if (state == GLUT_UP)
    {
        _currentX = x;
        _currentY = y;
        _isDragging = false;
    }

    refresh();
}

void MyCanvas::onMouseMotion(int x, int y)
{
    if (_isDragging)
    {
        _currentX = x;
        _currentY = y;
        refresh();
    }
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
        _circleDefined = false;
        _isDragging = false;
        refresh();
        break;
    }
}
