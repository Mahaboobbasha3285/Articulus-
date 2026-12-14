#include <vector>
#include <string>
#include <memory>
#include <cmath>
#include <cstdlib>
#include <iostream>
#define private public
#include "MyCanvas.h"
#undef private

static int failures = 0;
#define CHECK(cond, label) do { if (cond) std::cout << "PASS: " << label << "\n"; else { std::cout << "FAIL: " << label << "\n"; ++failures; } } while (0)

int main()
{
#if defined(TEST_PROBLEM1)
    MyCanvas canvas;
    canvas.reshape(600, 600);
    CHECK(canvas._grid.size() == 400, "P1 creates exactly 400 grid points");
    canvas.onMouseButton(GLUT_LEFT_BUTTON, GLUT_DOWN, 300, 300);
    canvas.onMouseMotion(410, 300);
    canvas.onMouseButton(GLUT_LEFT_BUTTON, GLUT_UP, 410, 300);
    int selected = 0;
    for (std::size_t i=0;i<canvas._grid.size();++i) if(canvas._grid[i].selected) ++selected;
    CHECK(selected > 0, "P1 drag rasterizes and selects circumference points");
    CHECK(canvas._hasCircle && !canvas._dragging, "P1 release finalizes circle state");
    CHECK(canvas._innerRadius <= canvas._outerRadius, "P1 inner radius does not exceed outer radius");
    canvas.onMouseButton(GLUT_LEFT_BUTTON, GLUT_DOWN, 250, 250);
    selected = 0;
    for (std::size_t i=0;i<canvas._grid.size();++i) if(canvas._grid[i].selected) ++selected;
    CHECK(selected == 0 && canvas._radius == 0.0, "P1 starting a new circle clears the previous raster result");
    canvas.onMouseButton(GLUT_LEFT_BUTTON, GLUT_UP, 250, 250);
    canvas.reshape(800, 500);
    selected = 0;
    for (std::size_t i=0;i<canvas._grid.size();++i) if(canvas._grid[i].selected) ++selected;
    CHECK(!canvas._hasCircle && !canvas._dragging && selected == 0, "P1 resize clears stale circle, drag, and selection state");
    canvas.onMouseButton(GLUT_LEFT_BUTTON, GLUT_DOWN, 400, 250);
    canvas.onMouseButton(GLUT_LEFT_BUTTON, GLUT_UP, 400, 250);
    selected = 0;
    for (std::size_t i=0;i<canvas._grid.size();++i) if(canvas._grid[i].selected) ++selected;
    CHECK(selected == 1, "P1 zero-radius circle uses one nearest-grid fallback point");
    canvas.onMouseButton(GLUT_LEFT_BUTTON, GLUT_DOWN, 35, 35);
    canvas.onMouseMotion(35, 115);
    canvas.onMouseButton(GLUT_LEFT_BUTTON, GLUT_UP, 35, 115);
    CHECK(canvas._hasCircle && !canvas._dragging, "P1 boundary-origin circle drag completes without invalid state");
#elif defined(TEST_PROBLEM2)
    MyCanvas canvas;
    canvas.reshape(600, 600);
    CHECK(canvas._grid.size() == 400, "P2 creates exactly 400 grid points");
    double cx=0, cy=0, r=0;
    canvas._grid[5*20+10].selected = true;
    canvas._grid[10*20+15].selected = true;
    canvas._grid[15*20+10].selected = true;
    CHECK(canvas.fitBestCircle(cx,cy,r), "P2 fits three non-collinear points");
    CHECK(std::isfinite(cx) && std::isfinite(cy) && std::isfinite(r) && r>0, "P2 returns finite positive circle parameters");
    for (std::size_t i=0;i<canvas._grid.size();++i) canvas._grid[i].selected=false;
    canvas._grid[10*20+5].selected=true;
    canvas._grid[10*20+15].selected=true;
    canvas._grid[5*20+10].selected=true;
    canvas._grid[15*20+10].selected=true;
    CHECK(canvas.fitBestCircle(cx,cy,r), "P2 fits four cardinal points on a known circle");
    const double expectedX=canvas._grid[10*20+10].x;
    const double expectedY=canvas._grid[10*20+10].y;
    const double expectedR=5.0*canvas._gridSpacingX;
    CHECK(std::fabs(cx-expectedX)<1.0e-6 && std::fabs(cy-expectedY)<1.0e-6 && std::fabs(r-expectedR)<1.0e-6,
          "P2 recovers known circle center and radius within tolerance");
    for (std::size_t i=0;i<canvas._grid.size();++i) canvas._grid[i].selected=false;
    for (int col=2; col<=17; ++col) canvas._grid[5*20+col].selected = true;
    CHECK(!canvas.fitBestCircle(cx,cy,r), "P2 rejects collinear selections");
    for (std::size_t i=0;i<canvas._grid.size();++i) canvas._grid[i].selected=false;
    // A long horizontal run with one point displaced by only 1/10000 of a grid spacing.
    // Directly modify a selected point to exercise a near-collinear input not
    // representable by integer-pixel mouse clicks.
    for (int col=2; col<=17; ++col) {
        canvas._grid[5*20+col].selected=true;
        canvas._grid[5*20+col].y=200.0;
    }
    canvas._grid[6*20+10].selected=true;
    canvas._grid[6*20+10].x=canvas._grid[5*20+10].x;
    canvas._grid[6*20+10].y=200.001;
    CHECK(!canvas.fitBestCircle(cx,cy,r), "P2 rejects nearly collinear selections as unstable");
    for (std::size_t i=0;i<canvas._grid.size();++i) canvas._grid[i].selected=false;
    CHECK(!canvas.fitBestCircle(cx,cy,r), "P2 rejects zero selected points");
    canvas._grid[0].selected=true;
    CHECK(!canvas.fitBestCircle(cx,cy,r), "P2 rejects one selected point");
    canvas._grid[1].selected=true;
    CHECK(!canvas.fitBestCircle(cx,cy,r), "P2 rejects two selected points");
    for (std::size_t i=0;i<canvas._grid.size();++i) canvas._grid[i].selected=false;
    canvas._grid[0].selected=true;
    canvas._grid[1].selected=true;
    canvas._grid[2].selected=true;
    canvas._grid[1].x=canvas._grid[0].x;
    canvas._grid[1].y=canvas._grid[0].y;
    canvas._grid[2].x=canvas._grid[0].x;
    canvas._grid[2].y=canvas._grid[0].y;
    CHECK(!canvas.fitBestCircle(cx,cy,r), "P2 deduplicates repeated coordinates and rejects fewer than three unique points");
    for (std::size_t i=0;i<canvas._grid.size();++i) canvas._grid[i].selected=false;
    canvas._grid[0].selected=true;
    canvas._hasFit=true;
    canvas.onKeyboard('C',0,0);
    CHECK(!canvas._grid[0].selected && !canvas._hasFit, "P2 C key clears selected points and prior fit");
#endif
    return failures == 0 ? 0 : 1;
}
