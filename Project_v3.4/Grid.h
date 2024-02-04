#ifndef GRID_H
#define GRID_H
#include <vector>
#include <algorithm>
#include <string>
#include "Boundary.h"



struct nameSelectionStruct{
	std::string name;
	bool assignment_status = false;
	std::vector<std::array<int, 2>> points;
	int index;

};

class Boundary;

// GRID
class Grid{

	private:
		double _length_x; 
		double _height_y;
		double _delta_x;
		double _delta_y;
		double initialValue;
		std::vector<Boundary> _Boundaries;
		
			
			
	public:
		std::vector<nameSelectionStruct> _name_selection;
	    	Grid(double l, double h, double deltax, double deltay);
		std::vector<std::vector<double>> gridPoints;
		std::vector<int> _periodic_Walls_Index;
		

		//change names here
		int Get_Columns();
		int Get_Rows();
		double delta_x();
		double delta_y();
		
		void update(std::vector<std::vector<double>>& gridpoints);
        	void set_initialValue(double iniVal);
        	void nameSelection(std::string name, std::vector<int> row, std::vector<int> column, int indx);
		void set_Boundary(Boundary& bndry);
		std::vector<Boundary>& get_Boundaries();
};


#endif
