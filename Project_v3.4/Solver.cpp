#include "Solver.h"
#include <iostream>
#include <iomanip>
#include <algorithm>


Solver::Solver(Grid& grid) : _grid(grid) {
    // Ask for the solver method when creating an instance of the Solver class
    std::cout << "\nPlease state the solver method from the options below.\n(jacobi or gauss)\nSolver Method: ";
    // std::cin >> _method;
    _method = "gauss";
    
    _rows = _grid.Get_Rows();
    _columns = _grid.Get_Columns();
}

void Solver::iterate_GhostLayers() {
    //Only Ghost layer for insulation is required to be updated. This code will not iterate through constant boundary condition.
    for (auto i : _grid.get_Boundaries()) {
        if (i.Get_Boundary_Type() == "Insulation") {
            i.applyInsulation();				
        }
        
        else if (i.Get_Boundary_Type() == "Periodic") {
        	
        	i.applyPeriodic();
        
        }			
    }
}

void Solver::iterate_Boundaries() {
    for (auto i : _grid.get_Boundaries()) {
        if (i.Get_Boundary_Type() == "Insulation") {
            i.applyInsulationBoundary();
        
        }
        
        if (i.Get_Boundary_Type() == "Convection") {
            i.applyConvectionBoundary();
        
        }
        
        if (i.Get_Boundary_Type() == "Periodic"){
        	i.applyPeriodicBoundary();
        }
    
    
    }


}

void Solver::iterate_InternalDomain() {

    if (_method == "jacobi"){
        iterateJacobi(_grid.gridPoints);
    
    }
    
    else if (_method == "gauss") {
        iterateGauss();
    
    }
}

void Solver::iterateJacobi(std::vector<std::vector<double>> oldGrid){

    for (auto row = 1; row < _rows-1; row++) {
        for (auto column = 1; column < _columns-1; column++) {
            _grid.gridPoints[row][column] = (oldGrid[row-1][column] + oldGrid[row+1][column] + oldGrid[row][column-1] + oldGrid[row][column+1])*0.25;
            
        }
    
    }

}

void Solver::iterateGauss() {
    for (auto row = 1; row < _rows-1; row++) {
        for (auto column = 1; column < _columns-1; column++) {
            _grid.gridPoints[row][column] = (_grid.gridPoints[row-1][column] + _grid.gridPoints[row+1][column] + _grid.gridPoints[row][column-1] + _grid.gridPoints[row][column+1])*0.25;
        
        }
    
    }
}

void Solver::iterate(int num_iter, double min_res) {
//    min_res = min_res * min_res;
    int iter = 0;
    int itercheck = 0;
    double Before_rms = 1;
    double After_rms = 0;
    _residual = std::abs(Before_rms - After_rms);
    do {        
        iterate_GhostLayers();
        iterate_Boundaries();
        iterate_InternalDomain();
        iter++;
        itercheck++;
        
        if (itercheck == 29){
        	Before_rms = calculate_RMS();
        }
        if (itercheck == 30){
        	After_rms = calculate_RMS();
        	_residual = std::abs(Before_rms - After_rms);
        	std::cout << "Iteration\t" << iter << "\t" << "Residual\t" << std::setprecision(6) << _residual << std::endl;
        	itercheck = 0;

        }
        
        
        
        }
    while((iter < num_iter) &&  (_residual > min_res));


}
////Iterator Functions Ends

double Solver::calculate_RMS() {
    double rms = 0;
    for (auto row = 0; row < _rows; row++) {
        for (auto column = 0; column < _columns; column++) {
            rms = rms + (_grid.gridPoints[row][column]*_grid.gridPoints[row][column]);
        }
        
    }
    return (rms/(_rows * _columns));
}
void Solver::set_Method(std::string method) { _method = method; }

double Solver::get_residual() { return _residual; }




