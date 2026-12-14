# Testing Report

## Automated checks

A small test harness is included in `QA_Tests`. It compiles the application logic against a lightweight GLUT/OpenGL stub, so the mouse and geometry code can be tested without opening a graphics window.

Run the regular tests from the package folder:

```bash
bash QA_Tests/run_tests.sh
```

To run the same tests with AddressSanitizer and UndefinedBehaviorSanitizer:

```bash
SANITIZE=1 bash QA_Tests/run_tests.sh
```

The script is also marked executable for systems that preserve executable file permissions. The latest verification completed successfully for both commands. An earlier sanitizer attempt in this environment failed during runtime initialization; the subsequent rerun completed all checks. The harness contains 20 checks across the two programs:

| Program | Checks | Coverage |
|---|---:|---|
| Problem 1 | 8 | Grid size, drag and release, selected circumference points, inner/outer radii, new-circle reset, resize reset, zero-radius fallback, boundary-origin drag |
| Problem 2 | 12 | Grid size, valid three-point fit, finite result, known-circle fit and accuracy, collinear and nearly-collinear rejection, zero/one/two-point handling, duplicate-coordinate rejection, clear command |

The known-circle test recovered the expected center and radius within `1e-6` pixels. The regular run and the latest AddressSanitizer/UndefinedBehaviorSanitizer rerun both completed all 20 checks. The harness uses a stub, so these results do not verify actual OpenGL rendering or Windows-specific behavior.

## Windows checks still required

The projects target Visual Studio 2013, Win32, and the v120 toolset. A Windows machine with the matching C++ toolset is still needed for these checks:

| Check | Status |
|---|---|
| Build Problem 1 in Visual Studio | Pending Windows verification |
| Build Problem 2 in Visual Studio | Pending Windows verification |
| Confirm `glut32.dll` loads and both apps start | Pending Windows verification |
| Check actual drawing, mouse input, keyboard input, and resizing | Pending Windows verification |
| Capture genuine screenshots of both applications | Pending Windows verification |

## Before submission

1. Extract the package on Windows.
2. Open each solution separately in Visual Studio.
3. Select `Debug | Win32` and build each project.
4. Run both applications and check the controls listed in the README.
5. Capture screenshots from the running applications. Suggested captures are the initial grid and completed result for each problem.
6. Update the Windows checks above only after they have actually been performed.

No screenshots or Windows build results have been fabricated or marked as complete.
