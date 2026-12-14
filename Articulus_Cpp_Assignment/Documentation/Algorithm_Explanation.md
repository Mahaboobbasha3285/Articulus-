# Algorithm Notes

## Grid used by both programs

Each window contains 20 columns and 20 rows, for 400 points in total. A 35-pixel margin is left around the grid. The horizontal and vertical spacing are calculated from the current window size:

- `spacingX = (width - 70) / 19`
- `spacingY = (height - 70) / 19`

The points store their pixel positions and whether they are selected. The grid is rebuilt when the window is resized.

## Problem 1: Circle Rasterization

1. Press and hold the left mouse button to set the circle center.
2. Move the mouse to change the radius. The radius is the distance from the center to the pointer.
3. Release the button to finish the circle.
4. For every grid point, calculate its distance from the center. Select it when that distance is within `0.55 * min(spacingX, spacingY)` of the circle radius.
5. If no grid point is close enough, select the nearest point. This keeps very small circles visible.

The smallest and largest distances from the center to the selected points become the inner and outer radii. The drawn circle is thick blue, the two boundary circles are thin red, selected grid points are blue, and the other points are gray.

Starting another circle clears the previous result. Resizing the window also clears the result because the grid positions have changed.

## Problem 2: Best-Fit Circle

### Selecting points

Left-click near a grid point to select it. Click it again to deselect it. The click must be within `0.42 * min(spacingX, spacingY)` of the point. Press `G` to fit a circle and `C` to clear the selection.

### Fitting the circle

The program uses the expanded circle equation:

`x*x + y*y + A*x + B*y + C = 0`

The three unknown values are found with a least-squares fit. In plain terms, the program chooses the circle that best matches all selected points overall, rather than forcing it through only three points.

Before building the equations, the code moves the points around their average position and scales them to a smaller coordinate range. This keeps the calculations better behaved. It then builds a 3-by-3 system from the selected points and solves it using Gaussian elimination with row pivoting.

The fitted center and radius are calculated from the three coefficients. The program rejects the fit if there are fewer than three distinct points, if the points lie on or very close to a straight line, or if the calculations do not produce a valid positive radius. These checks avoid displaying a misleading circle for unsuitable input.

### A short explanation for a demo or viva

- The user selects several points from the grid.
- The circle equation is expanded so the unknowns can be solved as a small linear system.
- Least squares uses all selected points to find the best overall fit.
- Coordinates are scaled before solving to reduce numerical problems.
- The result is converted back to pixel coordinates and drawn in red.

## Basic performance

Both programs work with a fixed grid of 400 points. Drawing, selecting the nearest point, and rasterizing a circle each require at most one pass over that grid. The circle fit also makes one pass over the selected points, followed by a fixed-size 3-by-3 solve.
