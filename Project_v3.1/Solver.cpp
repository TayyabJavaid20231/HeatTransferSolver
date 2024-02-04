#include "Solver.h"
#include <iostream>
#include <numeric>
#include <iomanip>
#include <algorithm>
#include <functional>


Solver::Solver(Grid& grid) : _grid(grid) {
    // Ask for the solver method when creating an instance of the Solver class
    std::cout << "\nPlease state the solver method from the options below.\n(jacobi or gauss)\nSolver Method: ";
    // std::cin >> _method;
    _method = "gauss";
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

    for (auto row = 1; row < _grid.Get_Rows()-1; row++) {
        for (auto column = 1; column < _grid.Get_Columns()-1; column++) {
            _grid.gridPoints[row][column] = (oldGrid[row-1][column] + oldGrid[row+1][column] + oldGrid[row][column-1] + oldGrid[row][column+1])*0.25;
            
        }
    
    }

}

void Solver::iterateGauss() {
    for (auto row = 1; row < _grid.Get_Rows()-1; row++) {
        for (auto column = 1; column < _grid.Get_Columns()-1; column++) {
            _grid.gridPoints[row][column] = (_grid.gridPoints[row-1][column] + _grid.gridPoints[row+1][column] + _grid.gridPoints[row][column-1] + _grid.gridPoints[row][column+1])*0.25;
        
        }
    
    }
}

void Solver::iterate(int num_iter, double min_res) {
    int iter = 0;
    double Before_rms = 1;
    double After_rms;
    int noofpoints = _grid.Get_Rows() * _grid.Get_Columns();
    do {        
        iterate_GhostLayers();
        iterate_Boundaries();
        iterate_InternalDomain();
        After_rms = calculate_RMS(noofpoints);
        _residual = std::abs(Before_rms - After_rms);
        iter++;
        Before_rms = After_rms;
        std::cout << "Iteration\t" << iter << "\t" << "Residual\t" << std::setprecision(6) << _residual << std::endl;
        }
    while((iter < num_iter) &&  (_residual > min_res));


}
////Iterator Functions Ends

double Solver::calculate_RMS(int& noofpoints) {
    double rms = 0.0;
    std::for_each( _grid.gridPoints.begin(), _grid.gridPoints.end(), [&](std::vector<double>& row){return rms = rms + std::accumulate(row.begin(), row.end(), 0.0, [](double acc, double x) { return acc + x * x; });} );
    return sqrt((rms/(noofpoints)));
}
void Solver::set_Method(std::string method) { _method = method; }

double Solver::get_residual() { return _residual; }




