#ifndef SOLVER_H
#define SOLVER_H
#include "Grid.h"
#include "Boundary.h"
#include <iostream>
#include <cmath>


class Grid;
class Boundary;
// SOLVER
class Solver  {

	private:
		std::string _method;
		Grid& _grid;
		double _residual;
		
	
	public:
		Solver(Grid& grid, std::string method = "m"); //  : _grid(grid)

		
		
		
////Iterator Functions Start

		void iterate_GhostLayers();
		
		void iterate_Boundaries();
		
		
		
		void iterate_InternalDomain();
		
		
		
		void iterateJacobi(std::vector<std::vector<double>> oldGrid);
		
		void iterateGauss();


		void iterate(int num_iter, double min_res);
		
////Iterator Functions Ends



		
		
		double calculate_RMS();
		
		
		
		void set_Method(std::string method);

		double get_residual();

};


#endif
