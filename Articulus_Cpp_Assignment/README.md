# Articulus C++ Assignment

This package contains two independent Visual Studio projects built by extending the supplied Articulus Canvas/GLUT starter framework.

## Contents

- `Problem1_CircleRasterization/CircleRasterization.sln`
  - 20 x 20 grid, mouse-drag circle, radial-error rasterization, inner/outer bounds, and reset-on-new-drag.
- `Problem2_BestFitCircle/BestFitCircle.sln`
  - 20 x 20 selectable grid, G to fit, C to clear, normalized algebraic least-squares circle fit, and Gaussian elimination with partial pivoting.
- `Documentation/Algorithm_Explanation.md`
- `Documentation/Testing_Report.md`
- `QA_Tests/` contains the repeatable stub-based test harness and runner.

The original GLUT header, 32-bit import library, and runtime DLL supplied in the starter archive are included in each project folder.

## Build environment

The supplied project targets **Visual Studio 2013 / Platform Toolset v120 / Win32**. Use a Visual Studio installation that has the v120 toolset and a Windows desktop C++ workload. The provided GLUT binaries are 32-bit, so build using **Win32**, not x64.

Open each `.sln` separately, select `Debug | Win32` or `Release | Win32`, then Build and Run. The post-build event copies `glut32.dll` next to the executable.

If Visual Studio reports that v120 is unavailable, install the Visual C++ 2013 toolset or retarget the project to an installed toolset while keeping the Win32 architecture and matching GLUT binaries.

## Controls

### Problem 1

- Hold the left mouse button at the desired circle center.
- Drag to set the radius.
- Release to rasterize the circumference.
- Start another left-button drag to clear the previous result and draw a new circle.
- ESC exits.

Grid points within 0.55 of the smaller grid spacing from the ideal circumference are highlighted. If no point meets that tolerance, the single nearest grid point is selected so a tiny or off-grid circle still has a visible raster result. The inner and outer radii are the minimum and maximum center-to-selected-point distances.

### Problem 2

- Left-click near a grid point to toggle its selection.
- Press `G` to calculate and display the best-fit circle.
- Press `C` to clear all selections and remove the fitted circle.
- ESC exits.

Clicks are accepted within 0.42 of the smaller grid spacing from a grid point.

## Notes

- The programs use the starter's OpenGL/GLUT drawing helpers and add the missing GLUT mouse-motion callback needed by Problem 1.
- The fitting algorithm is implemented in original C++ and does not require a third-party numerical library.
- Screenshots should be captured on the target Windows machine after building and running each application. No screenshots are fabricated in this package.
- The optional best-fit ellipse task is intentionally not included: the two mandatory tasks take priority, as specified by the assignment.

## Running the automated checks

From the extracted package folder, run:

```bash
bash QA_Tests/run_tests.sh
```

The script is also marked executable, so `QA_Tests/run_tests.sh` can be used on systems that preserve executable permissions. For AddressSanitizer and UndefinedBehaviorSanitizer checks, run:

```bash
SANITIZE=1 bash QA_Tests/run_tests.sh
```

The tests use a lightweight GLUT/OpenGL stub. They check application logic, not real window rendering.

## Verification performed in the preparation environment

- Both projects passed a C++11 syntax-only compilation using a small GLUT/OpenGL declaration stub. This checks the C++ source structure but is not a substitute for a Windows Visual Studio build.
- The included stub-based C++11 interaction tests passed for both projects (20 checks: Problem 1 = 8; Problem 2 = 12). Problem 1 verified 400 grid points, drag/release rasterization (28 selected points for a 110-pixel radius), resize-state clearing, zero-radius nearest-point fallback, and a boundary-origin drag.
- Problem 2 stub-based tests verified a valid three-point fit, recovery of a known circle from four cardinal points (within 1e-6 pixels), rejection of collinear and nearly collinear inputs, insufficient-point handling, duplicate-coordinate rejection, and the `C` clear command.
- The regular test run and a rerun with AddressSanitizer and UndefinedBehaviorSanitizer both completed successfully in the latest verification. Sanitizer results can depend on the host runtime; these checks do not replace Windows testing.
- Both `.vcxproj` and `.vcxproj.filters` files were parsed as valid XML. The test harness is included so the automated checks can be repeated.
- The Problem 1 resize-state defect and Problem 2 near-collinear numerical-stability gap identified during QA have been addressed.
- Actual OpenGL window rendering, Windows linking, and GLUT DLL loading still need confirmation on a Windows machine with Visual Studio v120. Genuine application screenshots are intentionally not fabricated; see `Documentation/Testing_Report.md` for pending target-machine checks.
