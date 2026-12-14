Articulus – C++ Coding Challenge



Overview



This repository contains solutions to the two problems in the Articulus C++ Coding Challenge. Both applications are developed in C++ using the provided Visual Studio project framework and GLUT graphics library.



The solutions demonstrate circle rasterization, grid-point selection, numerical computation, and graphical visualization.



Project Structure



Articulus\_Cpp\_Assignment/

│

├── README.md

│

├── Problem1\_CircleRasterization/

│   ├── Assignment.vcxproj

│   ├── main.cpp

│   ├── Canvas.h

│   ├── Canvas.cpp

│   ├── MyCanvas.h

│   ├── MyCanvas.cpp

│   ├── glut.h

│   ├── glut32.lib

│   └── glut32.dll

│

└── Problem2\_BestFitCircle/

&#x20;   ├── Assignment.vcxproj

&#x20;   ├── main.cpp

&#x20;   ├── Canvas.h

&#x20;   ├── Canvas.cpp

&#x20;   ├── MyCanvas.h

&#x20;   ├── MyCanvas.cpp

&#x20;   ├── glut.h

&#x20;   ├── glut32.lib

&#x20;   └── glut32.dll



Each problem is implemented as an independent Visual Studio application.





Problem 1 – Circle Rasterization



Objective



Develop an application that rasterizes a user-defined circle onto a 20 × 20 grid of points.



Implementation



\- Displays a 20 × 20 grid containing 400 gray points.

\- Uses the left mouse button to define the circle's center.

\- Mouse dragging determines the circle's radius.

\- Calculates the distance of each grid point from the circle center.

\- Highlights grid points near the circle circumference in blue.

\- Draws the original circle in blue.

\- Draws inner and outer boundary circles in red.

\- Allows the user to clear the current circle and create another.



Algorithm



The circle center is determined directly from the mouse-down position, without snapping it to a grid point.



The radius is calculated using the Euclidean distance formula:



r=√((x\_2-x\_1 )^2+(y\_2-y\_1 )^2 )



For each grid point, its distance from the circle center is calculated:



d=√((x-x\_c )^2+(y-y\_c )^2 )



A grid point is highlighted when:

|d-r|≤s/2



where:

\- d = distance of the grid point from the circle center - r = user-defined circle radius - s = grid spacing (20 pixels)

The inner and outer boundary circles are drawn at radii r-s/2 and r+s/2, respectively, with the inner radius limited to zero.



Controls

| Input | Action | |—|—| | Left mouse button + drag | Define circle | | C | Clear the current circle | | ESC | Exit application |







Problem 2 – Best-Fit Circle



Objective



Develop an independent application that generates a best-fit circle for a set of user-selected points on a 20 × 20 grid.



Implementation



\- Displays a 20 × 20 grid containing 400 gray points.

\- Allows users to select and deselect individual grid points.

\- Highlights selected points in blue.

\- Calculates the best-fit circle when the user presses G.

\- Displays the calculated circle on the grid.

\- Displays the calculated center coordinates and radius in the console.

\- Allows users to clear all selections and start again.



Algorithm



The application uses an algebraic least-squares circle-fitting method.



The general equation of a circle is:



(x-a)^2+(y-b)^2=r^2



Expanding and rearranging:

x^2+y^2+Ax+By+C=0



The coefficients A, B, and C are determined using the selected grid points.



The application constructs a system of three normal equations using the sums of the selected point coordinates and their powers.

The resulting system is solved using \*\*Gaussian elimination with partial pivoting\*\*.

The circle parameters are calculated as follows:



Center coordinates:

a=-A/2,  b=-B/2



Radius:

r=√(a^2+b^2-C)



The application checks whether at least three points have been selected and handles degenerate point configurations.



Controls

| Input | Action | |—|—| | Left-click a grid point | Select or deselect point | | G | Calculate and display best-fit circle | | C | Clear all selected points and fitted circle | | ESC | Exit application |



&#x20;Technologies and Dependencies

&#x20;**Programming Language:** C++ **- Graphics Framework:** Provided GLUT framework **- IDE / Build Environment:**   Microsoft Visual Studio Build Tools **- Platform:** Windows **- Project Configuration:** Win32 / Debug



The applications use the supplied Canvas framework for drawing points, circles, and handling mouse and keyboard input.





Build and Run Instructions



Both applications must be built and executed independently.



Prerequisites



\- Windows operating system

\- Microsoft Visual Studio or Visual Studio Build Tools

\- C++ build tools and MSBuild

\- GLUT files included in each project folder



Problem 1



Open the x64 Native Tools Command Prompt for Visual Studio.



Navigate to:

cmd

cd /d "C:\Users\Venka\OneDrive\Documents\Assignment\Articulus_Cpp_Assignment\Problem1_CircleRasterization"





Build:



cmd

msbuild Assignment.vcxproj /p:Configuration=Debug /p:Platform=Win32 /p:PlatformToolset=v145





Run:



cmd

Debug\\Assignment.exe



Problem 2



Navigate to:

cmd

cd /d "C:\Users\Venka\OneDrive\Documents\Assignment\Articulus_Cpp_Assignment\Problem2_BestFitCircle"





Build:



cmd

msbuild Assignment.vcxproj /p:Configuration=Debug /p:Platform=Win32 /p:PlatformToolset=v145





Run:



cmd

Debug\\Assignment.exe







Testing and Verification



Both applications were built and tested independently.



Problem 1 Test Results



| Test | Expected Behaviour | Status |

|---|---|---|

| Application launch | 20 × 20 grid displayed | Passed |

| Circle creation | Circle follows mouse dragging | Passed |

| Circumference detection | Nearby points highlighted in blue | Passed |

| Boundary visualization | Inner and outer red circles displayed | Passed |

| Clear operation | Circle removed | Passed |



Problem 2 Test Results



| Test | Expected Behaviour | Status |

|---|---|---|

| Application launch | 20 × 20 grid displayed | Passed |

| Point selection | Selected points turn blue | Passed |

| Point deselection | Selected points return to gray | Passed |

| Best-fit calculation | Circle calculated and displayed | Passed |

| Console output | Center and radius displayed | Passed |

| Clear operation | Selections and fitted circle cleared | Passed |

| Insufficient points | Displays an appropriate message | Passed |



Build Verification



| Application | Build Result | Warnings | Errors |

|---|---|---:|---:|

| Problem 1 – Circle Rasterization | Successful | 0 | 0 |

| Problem 2 – Best-Fit Circle | Successful | 0 | 0 |







Notes



\- Both problems are maintained as separate Visual Studio projects.

\- The applications share the provided Canvas framework but have independent problem-specific implementations.

\- The best-fit circle uses an algebraic least-squares approach.

\- The extra-credit best-fit ellipse implementation is not included.



&#x20;

Author



**C++ Coding Challenge – Articulus**





