
#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();

    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;

private:
    bool _isDragging;
    bool _circleDefined;

    int _startX;
    int _startY;
    int _currentX;
    int _currentY;
};

#endif
