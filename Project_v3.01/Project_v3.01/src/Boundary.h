#ifndef BOUNDARY_H
#define BOUNDARY_H
#include <string>
#include <vector>
#include <iostream>
#include <algorithm>
#include "Grid.h"


struct nameSelectionStruct;
class Grid;

// BOUNDARY
class Boundary {
	private:
		std::vector<std::array<int, 2>> _boundary_Points_Index;
		std::string _boundary_Type;
		double _temperature;
		double _temperature_inf;
		double _flux;
		
		Grid& _grid;
		double _h;
		double _k;
		std::vector<double> _ghost_layer;
		
		
		
		
	public:
		//improvement: initilization should implicitly take respective objective
		//Constructor
		Boundary(std::string& boundarytype, nameSelectionStruct& nmslctin, Grid& gridData, double temp_param = 0); // : _grid(gridData)
		
		
		void set_BoundaryTemperature(double temp);
		void applyInsulation();
		void applyPeriodic();
		
		// need improvement
		
		void applyInsulationBoundary();
		void applyConvectionBoundary();
		void applyPeriodicBoundary();
		std::vector<std::array<int, 2>> Get_Boundary_Points_Index();
		std::vector<double> Get_Ghost_layer();
		std::string Get_Boundary_Type();

};

#endif
