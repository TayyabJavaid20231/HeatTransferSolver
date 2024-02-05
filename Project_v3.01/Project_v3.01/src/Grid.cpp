#include "Grid.h"
#include <iostream>

Grid::Grid(double l, double h, double deltax, double deltay) {
    _length_x = l;
    _height_y = h;
    _delta_x = deltax;
    _delta_y = deltay;

        // Calculate the number of grid points in x and y directions
    double yGridPoints = _height_y / _delta_y;
    double xGridPoints = _length_x / _delta_x;

        // Initialize gridPoints with a size of xGridPoints and a default value of 95.3
    gridPoints = std::vector<std::vector<double>>(yGridPoints, std::vector<double>(xGridPoints,initialValue));

}

    
int Grid::Get_Columns() {return static_cast<int>(_length_x/_delta_x); }
int Grid::Get_Rows() { return static_cast<int>(_height_y/_delta_y); }


double Grid::delta_x() {return _delta_x; }
double Grid::delta_y() {return _delta_y; }


void Grid::update(std::vector<std::vector<double>>& gridpoints) {
    std::for_each(gridpoints.begin(), gridpoints.end(), [&](std::vector<double>& x){std::fill(x.begin(), x.end(), initialValue);});

}

void Grid::set_initialValue(double iniVal){
    initialValue = iniVal;
    update(gridPoints);
}

void Grid::nameSelection(std::string name, std::vector<int> row, std::vector<int> column, int indx) {
	std::vector<std::array<int,2>> points;
	std::for_each(row.begin(), row.end(), [&](int& i){for (auto j : column){points.push_back(std::array<int,2>{i,j});};});
	nameSelectionStruct x = {name, false, points, indx};
	_name_selection.push_back(x);
}

void Grid::set_Boundary(Boundary& bndry) {
    _Boundaries.push_back(bndry);
}


std::vector<Boundary>& Grid::get_Boundaries() {return _Boundaries;}
