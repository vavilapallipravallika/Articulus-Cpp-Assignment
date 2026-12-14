
#include "MyCanvas.h"
#include <iostream>
#include <cmath>
#include <algorithm>

MyCanvas::MyCanvas()
{
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::display()
{
    clear();
    for (int row = 0; row < 20; row++)
    {
        for (int col = 0; col < 20; col++)
        {
            int x = col * 20 + 10;
            int y = row * 20 + 10;

            if (bestFitMode ? pointsSelected[row][col] : selected[row][col])
            {
                drawPoint(x, y, 0, 0, 255);
            }
            else
            {
                drawPoint(x, y, 127, 127, 127);
            }
        }
    }
    if (!bestFitMode && radius > 0)
    {
        
        drawCircle(centerX, centerY, radius - 10, 255, 0, 0);

        drawCircle(centerX, centerY, radius + 10, 255, 0, 0);

        glLineWidth(3.5f);
        drawCircle(centerX, centerY, radius, 0, 0, 255);
        glLineWidth(1.3f);
    }
    if (bestFitMode && showBestFit)
    {
        glLineWidth(3.5f);

        drawCircle(
            static_cast<int>(bestCenterX),
            static_cast<int>(bestCenterY),
            static_cast<GLuint>(bestRadius),
            0, 0, 255
        );

        glLineWidth(1.3f);
    }
    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (bestFitMode)
    {
        if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
        {
            selectPoint(x, y);
        }
        return;
    }
    if (button == GLUT_LEFT_BUTTON)
    {
        if (state == GLUT_DOWN)
        {
            centerX = x;
            centerY = y;
            radius = 0;
            for (int row = 0; row < 20; row++)
            {
                for (int col = 0; col < 20; col++)
                {
                    selected[row][col] = false;
                }
            }
            isDragging = true;
        }
        else if (state == GLUT_UP)
        {
            isDragging = false;

            for (int row = 0; row < 20; row++)
            {
                for (int col = 0; col < 20; col++)
                {
                    int px = col * 20 + 10;
                    int py = row * 20 + 10;

                    int dx = px - centerX;
                    int dy = py - centerY;

                    double distance = std::sqrt(dx * dx + dy * dy);

                    if (distance >= radius - 10 && distance <= radius + 10)
                    {
                        selected[row][col] = true;
                    }
                }
            }
        }
    }

    refresh();
}
void MyCanvas::onMouseMotion(int x, int y)
{
    if (isDragging)
    {
        int dx = x - centerX;
        int dy = y - centerY;

        radius = static_cast<int>(std::sqrt(dx * dx + dy * dy));

        refresh();
    }
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    if (key == '1')
    {
        bestFitMode = false;
        showBestFit = false;
        refresh();
        return;
    }

    if (key == '2')
    {
        bestFitMode = true;
        refresh();
        return;
    }
    // Process keyboard events.
    std::cout << "Canvas::onKeyboard: '" << key << "', " << x << ", " << y << std::endl;
    switch (key) {
        case 'g':
case 'G':
    if (bestFitMode)
    {
        showBestFit = calculateBestFitCircle();

        if (!showBestFit)
        {
            std::cout << "Unable to calculate best-fit circle. Select at least 3 suitable points." << std::endl;
        }
    }
    break;
    case 'c':
    case 'C':
        for (int row = 0; row < 20; row++)
        {
            for (int col = 0; col < 20; col++)
            {
                pointsSelected[row][col] = false;
            }
        }
        showBestFit = false;
        break;
    case 27: // ESC
        exit(0);
        break;
    default:
        break;
    }
    refresh();
}
void MyCanvas::selectPoint(int x, int y)
{
    int col = x / 20;
    int row = y / 20;
    if (row >= 0 && row < 20 && col >= 0 && col < 20)
    {
        pointsSelected[row][col] = !pointsSelected[row][col];
    }

    refresh();
}
bool MyCanvas::calculateBestFitCircle()
{
    double sumX = 0, sumY = 0;
    double sumX2 = 0, sumY2 = 0;
    double sumXY = 0;
    double sumX3Y = 0, sumXY3 = 0;
    double sumX2Y2 = 0;

    int n = 0;

    for (int row = 0; row < 20; row++)
    {
        for (int col = 0; col < 20; col++)
        {
            if (pointsSelected[row][col])
            {
                double x = col * 20 + 10;
                double y = row * 20 + 10;

                double x2 = x * x;
                double y2 = y * y;

                sumX += x;
                sumY += y;
                sumX2 += x2;
                sumY2 += y2;
                sumXY += x * y;
                sumX3Y += x2 * x + x * y2;
                sumXY3 += x2 * y + y2 * y;
                sumX2Y2 += x2 + y2;

                n++;
            }
        }
    }

    if (n < 3)
        return false;

    double a[3][4] =
    {
        { sumX2, sumXY, sumX, -(sumX2 * 0 + sumX3Y) },
        { sumXY, sumY2, sumY, -(sumXY3) },
        { sumX, sumY, (double)n, -(sumX2 + sumY2) }
    };

    // Gaussian elimination with partial pivoting
    for (int i = 0; i < 3; i++)
    {
        int pivot = i;

        for (int j = i + 1; j < 3; j++)
        {
            if (std::fabs(a[j][i]) > std::fabs(a[pivot][i]))
                pivot = j;
        }

        if (std::fabs(a[pivot][i]) < 1e-10)
            return false;

        for (int j = 0; j < 4; j++)
            std::swap(a[i][j], a[pivot][j]);

        double divisor = a[i][i];

        for (int j = i; j < 4; j++)
            a[i][j] /= divisor;

        for (int j = 0; j < 3; j++)
        {
            if (j != i)
            {
                double factor = a[j][i];

                for (int k = i; k < 4; k++)
                    a[j][k] -= factor * a[i][k];
            }
        }
    }

    double A = a[0][3];
    double B = a[1][3];
    double C = a[2][3];

    bestCenterX = -A / 2.0;
    bestCenterY = -B / 2.0;

    double radiusSquared =
        bestCenterX * bestCenterX +
        bestCenterY * bestCenterY - C;

    if (radiusSquared <= 0)
        return false;

    bestRadius = std::sqrt(radiusSquared);

    return true;
}
