#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();
private:
    int centerX = 0;
    int centerY = 0;
    int radius = 0;
    bool selected[20][20] = {};
    bool isDragging = false;
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;
    bool pointsSelected[20][20] = {};

    double bestCenterX = 0;
    double bestCenterY = 0;
    double bestRadius = 0;

    bool showBestFit = false;
    bool bestFitMode = false;
    void selectPoint(int x, int y);
    bool calculateBestFitCircle();
};

#endif // MyCanvas_h
