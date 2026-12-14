
#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include <vector>

struct GridPoint
{
    int x;
    int y;
    bool selected;
};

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
    std::vector<GridPoint> _gridPoints;

    bool _fitDefined;
    double _fitCenterX;
    double _fitCenterY;
    double _fitRadius;

    int findNearestGridPoint(int x, int y);
    bool calculateBestFitCircle();
};

#endif
