# 2D Steady State Heat Transfer Solver

## Overview
Many physical phenomena, such as heat flow and fluid dynamics to name two examples, are able to be described through partial differential equations. 
Subsequently, being able to solve these systems for real scenarios is a task of interest. 
This interest can be in both the transient, that is the time development of the system, as well as the steady-state, or end-state, solutions. 
For this project, you will be looking at the steady-state solutions for the 2D [heat equation](https://en.wikipedia.org/wiki/Heat_equation).
![2D Heat Transfer Equation for Steady State](./heattransferequation.png)



## Prerequisites
The project is implemented using Object Oriented approach. There are 2 parts of code. The folder ProjectMain contains project for main run. Main project is compiled using cmake. 
Other folders are developed to study performance analysis. To study performance, you need valgrind tool as well. For further performance aspects, read Performance.md file. Performance.md file will highlight implementation of performance analysis. The current file will only highlight implementation of main project.



## Fundamentals
This code solves steady 2D Heat equation with finite difference scheme. The difference equations are formulated based of Upwind discretization. The present version only works for rectangular plate with structured grid. Multiple boundary conditions including conduction, convection, insulation and heat flux can be applied to each boundary. The solver uses Jacobi and Gauss Siedel method to iterate over the domain.
The code is developed in three classes. The "Grid" class generates the grid and maintains the database for variable. The "Boundary" class takes Grid object as a reference and regulate the boundaries while iteration. The "Solver" class contains both jacobi and gauss siedel method and iterate over the domain. It also requires Grid object as a reference. 

## Usage
At this stage of the project; the analytical and numerical solutions (Gauss Seidel and Jacobian), for various boundary conditions are implemented at `main.cpp`, `Grid.cpp`, `Boundary.cpp`, `Solver.cpp` and `AnalyticalSolver.cpp` files. Also, this time the inputs can be given by the users. The created model can solve constant temperature, constant heat flux, insulated, and convective boundary conditions.

The following commands can be followed to run main case.
1- Move to "built" directory in ProjectMain folder.
2- Delete "CMakeCache.txt" file, if any.
3- Configure configuration files with following command:	cmake ../src/.
4- Run following command to compile:				make
5- To run:							./output
6- To visualize, change the directory				../outputs
7- Then use python command as: 					python3 plot.py
This will generate output.png file. Please note that you can change line 5 and 13 in plot.py file to suit your needs.


The current model only solved for 2D problems. Consider it as a thin plate.
![2D conduction in a thin rectangular plate](./2dheattransfersetup.png)

The 2D heat transfer problem is defined in this project as following:
- Assumptions:
    - Steady State
    - 4 different boundary conditions (insulated, convective, constant temperature and consant heat flux)
    - dx = dy (equal intervals between finite difference nodes) 
    - no internal heat generation
- Dimensions and Geometry
    - Rectangular thin plate 
    - L = 0.5 meters (example case)
    - W = 1 meters (example case)
- Temperatures
    - T_1 = 50 Kelvin (example case)
    - T_2 = 150 Kelvin (example case)

The user may change the parameters and the orientation of the plate stated above in order to solve the similar problems. Furthermore, the solver method (Gauss Seidel and Jacobian) can be implemented just by function call. Analytical solution is only valid for constant temperature boundary case. 

## Results & Validation
Validation is done in the first submission. Since analytical solution is only possible for limited cases (all consant temperature boundary conditions), the RMSE comparison is not added to this version. However, the derived formulas for other boundary conditions are validated using "Fundamentals of Heat and Mass Transfer" book. Also, one can check the analytical solution if, boundary types of all walls are "Dirichlet" and 3 walls are at the same temperature.

## Contributors
- Ahmet Keles, go34gej@mytum.de
- Tayyab Javaid, tayyab.javaid@tum.de

