#include "Boundary.h"
#include <string>

Boundary::Boundary(std::string& boundarytype, nameSelectionStruct& nmslctin, Grid& gridData, double temp_param) : _grid(gridData), _boundary_Points_Index(nmslctin.points),  _boundary_Type(boundarytype) {

        nmslctin.assignment_status = true;


//why not vector initilization??
        for (auto i = 0; i< _boundary_Points_Index.size(); i++) {_ghost_layer.push_back(i);}
        
        
        if (_boundary_Type == "Dirichlet"){
        
        
            //ask for temperature
            if (temp_param == 0.0){
                std::cout << "\nPlease enter the temperature value for the stated wall (in Kelvin): ";
                std::cin >> _temperature;
            }
            else{
                _temperature = temp_param;
            }
            
            // _temperature = 50;
            //Setting up temperature at the boundary
            std::for_each(_boundary_Points_Index.begin(), _boundary_Points_Index.end(), [&](std::array<int,2>& x) {gridData.gridPoints[x[0]][x[1]] = _temperature;});
        
        }
        else if (_boundary_Type == "Insulation"){
        	//for (auto i = 0; i < _boundary_Points_Index.size(); i++) {_ghost_layer.push_back(i);}
        	_flux = 0;
        	applyInsulation();
        }
        
        
        else if (_boundary_Type == "Flux") {
            // ask  for gradient, i.e flux
            std::cout << "\nPlease enter the heat flux (in W/m^2): ";
            std::cin >> _flux;
            std::cout << "\n";
            //_flux = -15;
            // ask for Temperature_inf
            std::cout << "\nPlease enter the temperature_inf (in Kelvin): ";
            std::cin >> _temperature_inf;
            //_temperature_inf = 300;
            
//				if (_boundary_Points_Index[0][0] == _boundary_Points_Index[1][0]){double delta = _grid.delta_x();}
//				else {double delta = _grid.delta_y();}
            
            
            std::for_each(_boundary_Points_Index.begin(), _boundary_Points_Index.end(), [&](std::array<int,2>& x){_grid.gridPoints[x[0]][x[1]] =   _temperature_inf - (_flux * _grid.delta_x());});
            //for (auto i = 0; i< _ghost_layer.size(); i++) {_ghost_layer[i] = _temperature_inf;}
        
        }
        
        
        else if (_boundary_Type == "Convection") {
            // ask  for h and k
            std::cout << "\nPlease enter the convection heat transfer coefficient h (in W/m^2.K): ";
            std::cin >> _h;
            std::cout << "\n";
            //_h = 1;
            std::cout << "\nPlease enter the thermal conductivity (in W/m.K): ";
            std::cin >> _k;
            std::cout << "\n";
            //_k = 1;
            // ask for Temperature_inf
            std::cout << "\nPlease enter the temperature_inf (in Kelvin): ";
            std::cin >> _temperature_inf;
            //_temperature_inf = 350;
            //for (auto i = 0; i< _ghost_layer.size(); i++) {_ghost_layer[i] = _temperature_inf;}

        
        
        }
        
        else if (_boundary_Type == "Periodic") {
        	//for (auto i = 0; i< _ghost_layer.size(); i++) {_ghost_layer[i] = _grid.gridPoints[_boundary_Points_Index[i][0]][_boundary_Points_Index[i][1]];}
        	applyPeriodic();
        	_grid._periodic_Walls_Index.push_back(nmslctin.index);
        		
        	std::string otherPeriodic;
           	while (true) {
        		std::cout << "\n Enter second boundary for periodicity, TopWall, BottomWall, RightWall, LeftWall\n";
        		std::cin >> otherPeriodic;
        		if (otherPeriodic != nmslctin.name) {
        			for (auto& nm : _grid._name_selection) {

					if (nm.name == otherPeriodic){
						_grid._periodic_Walls_Index.push_back(nm.index);
						nm.assignment_status = true;
						break;
					}
					
				}		
        			break;
        		}
        		std::cout << "Not same wall\n";
        	}     	   
        }
        
        _grid.set_Boundary(*this);
            
    
    }
    // Constructor ended

void Boundary::set_BoundaryTemperature(double temp) {
    _temperature = temp;
    std::for_each(_boundary_Points_Index.begin(), _boundary_Points_Index.end(), [&](std::array<int,2>& x) {_grid.gridPoints[x[0]][x[1]] = _temperature;});
}



void Boundary::applyInsulation() {
    
    for (auto idx = 0; idx < _boundary_Points_Index.size(); idx++) {
            _ghost_layer[idx] = _grid.gridPoints[_boundary_Points_Index[idx][0]][_boundary_Points_Index[idx][1]];        
    }
}


void Boundary::applyPeriodic() {
	for (auto i = 0; i< _ghost_layer.size(); i++) {_ghost_layer[i] = _grid.gridPoints[_boundary_Points_Index[i][0]][_boundary_Points_Index[i][1]];}

}

// need improvement
void Boundary::applyInsulationBoundary() {
    double j_minus1, i_minus1, j_plus1, i_plus1;
    for (auto i=1; i <  _boundary_Points_Index.size()-1; i++) {
    
        if ((_boundary_Points_Index[i][0] - 1) == -1){  j_minus1 = _ghost_layer[i]; }
        else { j_minus1 = _grid.gridPoints[_boundary_Points_Index[i][0]-1][_boundary_Points_Index[i][1]];}
        
        if ((_boundary_Points_Index[i][1] - 1) == -1){  i_minus1 = _ghost_layer[i]; }
        else{ i_minus1 = _grid.gridPoints[_boundary_Points_Index[i][0]][_boundary_Points_Index[i][1]-1];}
        
        if ((_boundary_Points_Index[i][0] + 1) == _grid.Get_Rows()){  j_plus1 = _ghost_layer[i]; }
        else{ j_plus1 = _grid.gridPoints[_boundary_Points_Index[i][0]+1][_boundary_Points_Index[i][1]];}
        
        if ((_boundary_Points_Index[i][1] + 1) == _grid.Get_Rows()){  i_plus1 = _ghost_layer[i]; }
        else{ i_plus1 = _grid.gridPoints[_boundary_Points_Index[i][0]][_boundary_Points_Index[i][1]+1];}
        
        
        _grid.gridPoints[_boundary_Points_Index[i][0]][_boundary_Points_Index[i][1]] = (i_minus1 + i_plus1 + j_minus1 + j_plus1)/4;
        
    }

}

void Boundary::applyConvectionBoundary() {
    //develop function to check BC or calculate value
    if (_boundary_Points_Index[0][0] == _boundary_Points_Index[1][0]) {
        if (_boundary_Points_Index[0][0] == 0) {
            for (auto i=0; i <  _boundary_Points_Index.size(); i++) {
                _grid.gridPoints[_boundary_Points_Index[i][0]][_boundary_Points_Index[i][1]] = ((_h * _grid.delta_x() * _temperature_inf) - (_k * _grid.gridPoints[_boundary_Points_Index[i][0]+1][_boundary_Points_Index[i][1]])) / (_h*_grid.delta_x() - _k);
            }
        }
        else {
            for (auto i=0; i <  _boundary_Points_Index.size(); i++) {
                _grid.gridPoints[_boundary_Points_Index[i][0]][_boundary_Points_Index[i][1]] = ((_h * _grid.delta_x() * _temperature_inf) - (_k * _grid.gridPoints[_boundary_Points_Index[i][0]-1][_boundary_Points_Index[i][1]])) / (_h*_grid.delta_x() - _k);
            }
        }
        }

    
    
    else {
        if (_boundary_Points_Index[0][1] == 0) {
            for (auto i=0; i <  _boundary_Points_Index.size(); i++) {
                _grid.gridPoints[_boundary_Points_Index[i][0]][_boundary_Points_Index[i][1]] = ((_h * _grid.delta_y() * _temperature_inf) - (_k * _grid.gridPoints[_boundary_Points_Index[i][0]][_boundary_Points_Index[i][1]+1])) / (_h*_grid.delta_y() - _k);
        
            }
        }
        else {
            for (auto i=0; i <  _boundary_Points_Index.size(); i++) {
                _grid.gridPoints[_boundary_Points_Index[i][0]][_boundary_Points_Index[i][1]] = ((_h * _grid.delta_y() * _temperature_inf) - (_k * _grid.gridPoints[_boundary_Points_Index[i][0]][_boundary_Points_Index[i][1]-1])) / (_h*_grid.delta_y() - _k);
        
        }
    
    
    }
    
    }

}


void Boundary::applyPeriodicBoundary() {
    double j_minus1, i_minus1, j_plus1, i_plus1;
    for (auto i=1; i <  _boundary_Points_Index.size()-1; i++) {
    
        if ((_boundary_Points_Index[i][0] - 1) == -1){  j_minus1 = _ghost_layer[i]; }
        else { j_minus1 = _grid.gridPoints[_boundary_Points_Index[i][0]-1][_boundary_Points_Index[i][1]];}
        
        if ((_boundary_Points_Index[i][1] - 1) == -1){  i_minus1 = _ghost_layer[i]; }
        else{ i_minus1 = _grid.gridPoints[_boundary_Points_Index[i][0]][_boundary_Points_Index[i][1]-1];}
        
        if ((_boundary_Points_Index[i][0] + 1) == _grid.Get_Rows()){  j_plus1 = _ghost_layer[i]; }
        else{ j_plus1 = _grid.gridPoints[_boundary_Points_Index[i][0]+1][_boundary_Points_Index[i][1]];}
        
        if ((_boundary_Points_Index[i][1] + 1) == _grid.Get_Rows()){  i_plus1 = _ghost_layer[i]; }
        else{ i_plus1 = _grid.gridPoints[_boundary_Points_Index[i][0]][_boundary_Points_Index[i][1]+1];}
        
        
        _grid.gridPoints[_boundary_Points_Index[i][0]][_boundary_Points_Index[i][1]] = (i_minus1 + i_plus1 + j_minus1 + j_plus1)/4;
        
    }
    std::vector<std::array<int,2>>& Periodic2Idx = _grid._name_selection[_grid._periodic_Walls_Index[1]].points;
    for (auto ind = 0; ind < _boundary_Points_Index.size(); ind++) {
    	
    	_grid.gridPoints[Periodic2Idx[ind][0]][Periodic2Idx[ind][1]] = _grid.gridPoints[_boundary_Points_Index[ind][0]][_boundary_Points_Index[ind][1]];
    
    }
}




std::vector<std::array<int, 2>> Boundary::Get_Boundary_Points_Index() {return _boundary_Points_Index;}
std::vector<double> Boundary::Get_Ghost_layer() {return _ghost_layer;}
std::string Boundary::Get_Boundary_Type() {return _boundary_Type; }



