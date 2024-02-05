// libraries used here
#include "Grid.h"
#include "Boundary.h"
#include "Solver.h"
#include <numeric>
#include <array>
#include <iostream>
#include <fstream>
#include <iomanip>
#include <chrono>

// maybe external file 
std::vector<int> makeVector(int start, int end = 0) {
	if (end != 0) {
		std::vector<int> vec(end-start);
		std::iota(vec.begin(), vec.end(), 0);
		return vec;
	}
	else {
		std::vector<int> vec = {start};
		return vec;
	
	}

}



void writeCSV(const std::string& filename, const std::vector<std::vector<double>>& data) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error opening file: " << filename << std::endl;
        return;
    }

    for (const auto& row : data) {
        for (auto i = 0; i < row.size(); ++i) {
            file << row[i];
            if (i != row.size() - 1) {
                file << ",";
            }
        }
        file << std::endl;
    }

    file.close();
}



void test1(){
    // define the geometry x, y, dx=dy
    double x,y,dx,dy;
    x  = 1.0;
    y  = 2.0;
    dx = 0.2; 
    dy = dx;
    // Boundary Conditions: All constant temperature
    std::string boundary_left, boundary_right, boundary_up, boundary_bot;
    boundary_left  = "Dirichlet";
    boundary_right = "Dirichlet";
    boundary_up    = "Dirichlet";
    boundary_bot   = "Dirichlet";
    // std::array<std::string, 4> boundaries {"Dirichlet","Dirichlet","Dirichlet","Dirichlet"};
    // temperature values for each wall in K
    double temp_left, temp_right, temp_up, temp_bot;
    temp_left = 50.0;
    temp_right = 150.0;
    temp_up = 50.0;
    temp_bot = 50.0;
    std::array<double, 4> temps {50, 50, 150, 50};
    // solver method : jacobi or gauss, actually both and comparison
    std::string method_1 = "jacobi";
    std::string method_2 = "gauss";

    // configuration1:
    Grid myGrid(x,y,dx,dy);
    
    myGrid.nameSelection("TopWall", makeVector(0), makeVector(0,myGrid.Get_Columns()), 0);
    myGrid.nameSelection("BottomWall", makeVector(myGrid.Get_Rows()-1), makeVector(0,myGrid.Get_Columns()), 1);
    myGrid.nameSelection("LeftWall", makeVector(0,myGrid.Get_Rows()), makeVector(0), 2);
    myGrid.nameSelection("RightWall", makeVector(0,myGrid.Get_Rows()), makeVector(myGrid.Get_Columns()-1), 3);
    
    
    Boundary boundary_upp(boundary_up, myGrid._name_selection[0], myGrid, temp_up);
    Boundary boundary_bott(boundary_bot, myGrid._name_selection[1], myGrid, temp_bot);
    Boundary boundary_leftt(boundary_left, myGrid._name_selection[2], myGrid, temp_up);
    Boundary boundary_rightt(boundary_right, myGrid._name_selection[3], myGrid, temp_right);

    // 	for (auto i : myGrid._name_selection) {
	// 	if (!i.assignment_status){
	// 		std::cout << "\n" << i.name << ":";
	// 		std::cin >> BoundaryType;
	// 		Boundary boundary(BoundaryType, i, myGrid);
	// 	}
	// }


    // int j = 0;
    // for (auto i : myGrid._name_selection) {
	// 	if (!i.assignment_status){
	// 		Boundary boundary(boundaries[j], i, myGrid, temps[j]);
    //         j++;
	// 	}
	// }

    Solver solver(myGrid);
    int numberOfIterations;
	//std::cout << "\nMaximum number of iterations\n";
	//std::cin >> numberOfIterations;
    	numberOfIterations = 1e3;
	
	double min_residual;
	//std::cout << "\nMinimum Residual\n";
	//std::cin >> min_residual;
	min_residual = 1e-4;

	solver.iterate(numberOfIterations, min_residual);    
    writeCSV("../outputs/output_test1.csv", myGrid.gridPoints);
}




int main() {
    test1();
    // setting the precision to 3 decimal to show more organized
    
    /*
    std::cout.precision(3);
    std::cout.setf(std::ios::fixed);
   
    std::cout <<"\n*-----------------------------------------------------*\n"
    << "This is a PDE solver for 2D Steady State Heat Transfer!\n" 
    << "\nUsing this code, a 2D heat transfer equation can be solved\nfor various boundary conditions using 2 different numerical methods.\n";

    std::cout << "\n Simple Domain in the below:\n";
    std::cout << "\n          Top wall\n          --------\n          |      |\nLeft Wall |      | Right Wall\n          |      |\n          --------\n         Bottom Wall\n";
   
    double x,y,dx,dy;

    // std::cout << "\nPlease first enter the dimensions (x, y) of rectangular domain and the size of each step (dx)\nNote: In this solver dx corresponds to increment in both x and y direction (dx = dy)\n";
    // std::cout << "\n***Note: For an example case x=0.5, y=1.0, dx=0.1 can be used!\n";
    // std::cout << "\nx: ";
    // std::cin >> x;
    // std::cout << "\ny: ";
    // std::cin >> y;
    // std::cout << "\ndx: ";
    // std::cin >> dx;
    
    x = 1.0;
    y = 1.0;
    dx = 0.01;


    dy = dx;
    Grid myGrid(x,y,dx,dy);
	//Grid myGrid(0.5,1,0.1,0.1);

    // initial temperature value for each node
	myGrid.set_initialValue(85);

    std::string BoundaryType;
    
    myGrid.nameSelection("TopWall", makeVector(0), makeVector(0,myGrid.Get_Columns()), 0);
    myGrid.nameSelection("BottomWall", makeVector(myGrid.Get_Rows()-1), makeVector(0,myGrid.Get_Columns()), 3);
    myGrid.nameSelection("LeftWall", makeVector(0,myGrid.Get_Rows()), makeVector(0), 1);
    myGrid.nameSelection("RightWall", makeVector(0,myGrid.Get_Rows()), makeVector(myGrid.Get_Columns()-1), 2);
    
    

    

    std::cout << "\nPlease state the boundary conditions for each wall from the options below.\n(Dirichlet, Insulation, Flux or Convection)\nNote: Dirichlet stands for constant temperature boundary condition.\n";
    std::cout << "\n***Note: For an example case Dirichlet for all walls and 50 50 150 50 Kelvin values can be used!\n";
	for (auto i : myGrid._name_selection) {
		if (!i.assignment_status){
			std::cout << "\n" << i.name << ":";
			std::cin >> BoundaryType;
			Boundary boundary(BoundaryType, i, myGrid);
		}
	}

	auto start = std::chrono::high_resolution_clock::now();
	// just call this method and put error comparison in solver class
	Solver solver(myGrid);
	

	int numberOfIterations;
	//std::cout << "\nMaximum number of iterations\n";
	//std::cin >> numberOfIterations;
    	numberOfIterations = 1e5;
	
	double min_residual;
	//std::cout << "\nMinimum Residual\n";
	//std::cin >> min_residual;
	min_residual = 1e-6;

	solver.iterate(numberOfIterations, min_residual);
	
	
	
	
	auto end = std::chrono::high_resolution_clock::now();

    // Calculate the duration of the code execution
    std::chrono::duration<double> duration = end - start;

    // Output the duration in seconds
    std::cout << "Time taken: " << duration.count() << " seconds" << std::endl;
    

	
	
	writeCSV("../outputs/output.csv", myGrid.gridPoints);
	*/



}
