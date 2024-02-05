// libraries used here
#include "Grid.h"
#include "Boundary.h"
#include "Solver.h"
#include "AnalyticalSolution.cpp"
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
    std::cout.precision(4);
    std::cout.setf(std::ios::fixed);
    // define the geometry x, y, dx=dy
    double x,y,dx,dy;
    x  = 1.0;
    y  = 2.0;
    dx = 0.01;
    dy = dx;
    // Boundary Conditions: All constant temperature
    std::string boundary_left, boundary_right, boundary_up, boundary_bot;
    boundary_left  = "Dirichlet";
    boundary_right = "Dirichlet";
    boundary_up    = "Dirichlet";
    boundary_bot   = "Dirichlet";
    std::array<std::string, 4> boundaries {boundary_up, boundary_bot, boundary_left, boundary_right};
    // temperature values for each wall in K
    double temp_left, temp_right, temp_up, temp_bot;
    temp_left = 50.0;
    temp_right = 150.0;
    temp_up = 50.0;
    temp_bot = 50.0;
    std::array<double, 4> temps {temp_up, temp_bot, temp_left, temp_right};
    // solver method : jacobi or gauss, actually both and comparison
    std::string method_j = "jacobi";
    std::string method_g = "gauss";

    std::cout << "*--------------------------------------------*\n";
    std::cout << "Test #1 : Compare Jacobian and Gauss Solutions for given conditions.\n"; 
    std::cout << "Predefined conditions : \n";
    std::cout << "Dimensions (x, y)\t\t: ( " << x << " " << y << " ) and the step size (dx): " << dx <<std::endl;
    std::cout << "Top wall boundary type\t\t: " << boundary_up << " with Temperature : " << temp_up << std::endl;
    std::cout << "Left wall boundary type\t\t: " << boundary_left << " with Temperature : " << temp_left << std::endl;
    std::cout << "Right wall boundary type\t: " << boundary_right << " with Temperature : " << temp_right << std::endl;
    std::cout << "Bottom wall boundary type\t: " << boundary_bot << " with Temperature : " << temp_bot << std::endl;
    std::cout << "Methods to be compared here\t: " << method_g << " and " << method_j << " and Analytical solution" << std::endl;
    std::cout << "Note: analytical solution is only possible for these boundary conditions\n";   

    // test configuration1 jacobi:
    Grid myGrid_jacobi(x,y,dx,dy);
    myGrid_jacobi.set_initialValue(85);
    myGrid_jacobi.nameSelection("TopWall", makeVector(0), makeVector(0,myGrid_jacobi.Get_Columns()), 0);
    myGrid_jacobi.nameSelection("BottomWall", makeVector(myGrid_jacobi.Get_Rows()-1), makeVector(0,myGrid_jacobi.Get_Columns()), 3);
    myGrid_jacobi.nameSelection("LeftWall", makeVector(0,myGrid_jacobi.Get_Rows()), makeVector(0), 1);
    myGrid_jacobi.nameSelection("RightWall", makeVector(0,myGrid_jacobi.Get_Rows()), makeVector(myGrid_jacobi.Get_Columns()-1), 2);

    int j=0;
    for (auto i : myGrid_jacobi._name_selection){
        if(!i.assignment_status){
            Boundary boundary_jacobi(boundaries[j], i , myGrid_jacobi, temps[j]);
            j++;
        }
    }
    // test configuration2 gauss:
    Grid myGrid_gauss(x,y,dx,dy);
    myGrid_gauss.set_initialValue(85);
    myGrid_gauss.nameSelection("TopWall", makeVector(0), makeVector(0,myGrid_gauss.Get_Columns()), 0);
    myGrid_gauss.nameSelection("BottomWall", makeVector(myGrid_gauss.Get_Rows()-1), makeVector(0,myGrid_gauss.Get_Columns()), 3);
    myGrid_gauss.nameSelection("LeftWall", makeVector(0,myGrid_gauss.Get_Rows()), makeVector(0), 1);
    myGrid_gauss.nameSelection("RightWall", makeVector(0,myGrid_gauss.Get_Rows()), makeVector(myGrid_gauss.Get_Columns()-1), 2);

    j=0;
    for (auto i : myGrid_gauss._name_selection){
        if(!i.assignment_status){
            Boundary boundary_gauss(boundaries[j], i , myGrid_gauss, temps[j]);
            j++;
        }
    }    

    int numberOfIterations {1000};
    double min_residual {1e-6};

    Solver solver_jacobi(myGrid_jacobi, method_j);
	solver_jacobi.iterate(numberOfIterations, min_residual); 
    writeCSV("../outputs/Test1_temperatures_jacobi.csv", myGrid_jacobi.gridPoints);

    Solver solver_gauss(myGrid_gauss, method_g);
	solver_gauss.iterate(numberOfIterations, min_residual); 
    writeCSV("../outputs/Test1_temperatures_gauss.csv", myGrid_gauss.gridPoints);

    std::vector<std::vector<double>> Temp_analytical;
    Temp_analytical = analyticalSolution(dx, x-dx, y-dx, temp_right, temp_left);

    std::cout << "Test is done!" << std::endl;
    writeCSV("../outputs/Test1_temperatures_analytical.csv", Temp_analytical);

    // comparison part RMSE, excluding boundary grid points 
    double sumSquaredError = 0.0;
    double error = 0;
    for (size_t i = 1; i < myGrid_jacobi.gridPoints.size()-1; ++i) {
        for (size_t j = 1; j < myGrid_jacobi.gridPoints[0].size()-1; ++j) {
            error = myGrid_jacobi.gridPoints[i][j] - myGrid_gauss.gridPoints[i][j];
            sumSquaredError += error * error;
        }
    }
    double defined_error = 1e-1;
    double rmse = std::sqrt(sumSquaredError) /((myGrid_jacobi.gridPoints.size()-2)*(myGrid_jacobi.gridPoints.size()-2));
    std::cout << "The RMSE value calculated : " << rmse << std::endl;
    if(rmse < defined_error){
        std::cout << "Test passed!\nThe difference between two solution in given conditions is smaller than 1e-1, \nwhich is suitable for this project purpose!"<<std::endl;
        
    }
}


// test 2 evaluating the time for 3 different mesh arrangement

void test2(){
    // time and accuracy comparison
    std::cout.precision(4);
    std::cout.setf(std::ios::fixed);
    // define the geometry x, y, dx=dy
    double x,y,dx_1,dx_2,dx_3;
    x  = 1.0;
    y  = 2.0;
    // dx is subject to change
    dx_1 = 0.1;
    dx_2 = 0.01;
    dx_3 = 0.001;
    // Boundary Conditions: All constant temperature
    std::string boundary_left, boundary_right, boundary_up, boundary_bot;
    boundary_left  = "Dirichlet";
    boundary_right = "Dirichlet";
    boundary_up    = "Dirichlet";
    boundary_bot   = "Dirichlet";
    std::array<std::string, 4> boundaries {boundary_up, boundary_bot, boundary_left, boundary_right};
    // temperature values for each wall in K
    double temp_left, temp_right, temp_up, temp_bot;
    temp_left = 50.0;
    temp_right = 150.0;
    temp_up = 50.0;
    temp_bot = 50.0;
    std::array<double, 4> temps {temp_up, temp_bot, temp_left, temp_right};
    // solver method : jacobi or gauss, actually both and comparison
    std::string method_j = "jacobi";
    std::string method_g = "gauss";

    std::cout << "*--------------------------------------------*\n";
    std::cout << "Test #2 : Using Gauss method Compare the accuracy vs time spent for different step_sizes.\n"; 
    std::cout << "Predefined conditions : \n";
    std::cout << "Dimensions (x, y)\t\t: ( " << x << " " << y << " )" << std::endl; 
    std::cout << "The step sizes :\t\t(dx_1): " << dx_1 << "\t(dx_2): " << dx_2 << "\t(dx_3): " << dx_3 << std::endl;
    std::cout << "Top wall boundary type\t\t: " << boundary_up << " with Temperature : " << temp_up << std::endl;
    std::cout << "Left wall boundary type\t\t: " << boundary_left << " with Temperature : " << temp_left << std::endl;
    std::cout << "Right wall boundary type\t: " << boundary_right << " with Temperature : " << temp_right << std::endl;
    std::cout << "Bottom wall boundary type\t: " << boundary_bot << " with Temperature : " << temp_bot << std::endl;

    // test configuration1 jacobi:
    Grid myGrid_jacobi_1(x,y,dx_1,dx_1);
    myGrid_jacobi_1.set_initialValue(85);
    myGrid_jacobi_1.nameSelection("TopWall", makeVector(0), makeVector(0,myGrid_jacobi_1.Get_Columns()), 0);
    myGrid_jacobi_1.nameSelection("BottomWall", makeVector(myGrid_jacobi_1.Get_Rows()-1), makeVector(0,myGrid_jacobi_1.Get_Columns()), 3);
    myGrid_jacobi_1.nameSelection("LeftWall", makeVector(0,myGrid_jacobi_1.Get_Rows()), makeVector(0), 1);
    myGrid_jacobi_1.nameSelection("RightWall", makeVector(0,myGrid_jacobi_1.Get_Rows()), makeVector(myGrid_jacobi_1.Get_Columns()-1), 2);

    int j=0;
    for (auto i : myGrid_jacobi_1._name_selection){
        if(!i.assignment_status){
            Boundary boundary_jacobi_1(boundaries[j], i , myGrid_jacobi_1, temps[j]);
            j++;
        }
    }

    Grid myGrid_jacobi_2(x,y,dx_2,dx_2);
    myGrid_jacobi_2.set_initialValue(85);
    myGrid_jacobi_2.nameSelection("TopWall", makeVector(0), makeVector(0,myGrid_jacobi_2.Get_Columns()), 0);
    myGrid_jacobi_2.nameSelection("BottomWall", makeVector(myGrid_jacobi_2.Get_Rows()-1), makeVector(0,myGrid_jacobi_2.Get_Columns()), 3);
    myGrid_jacobi_2.nameSelection("LeftWall", makeVector(0,myGrid_jacobi_2.Get_Rows()), makeVector(0), 1);
    myGrid_jacobi_2.nameSelection("RightWall", makeVector(0,myGrid_jacobi_2.Get_Rows()), makeVector(myGrid_jacobi_2.Get_Columns()-1), 2);

    j=0;
    for (auto i : myGrid_jacobi_2._name_selection){
        if(!i.assignment_status){
            Boundary boundary_jacobi_2(boundaries[j], i , myGrid_jacobi_2, temps[j]);
            j++;
        }
    }

    Grid myGrid_jacobi_3(x,y,dx_3,dx_3);
    myGrid_jacobi_3.set_initialValue(85);
    myGrid_jacobi_3.nameSelection("TopWall", makeVector(0), makeVector(0,myGrid_jacobi_3.Get_Columns()), 0);
    myGrid_jacobi_3.nameSelection("BottomWall", makeVector(myGrid_jacobi_3.Get_Rows()-1), makeVector(0,myGrid_jacobi_3.Get_Columns()), 3);
    myGrid_jacobi_3.nameSelection("LeftWall", makeVector(0,myGrid_jacobi_3.Get_Rows()), makeVector(0), 1);
    myGrid_jacobi_3.nameSelection("RightWall", makeVector(0,myGrid_jacobi_3.Get_Rows()), makeVector(myGrid_jacobi_3.Get_Columns()-1), 2);

    j=0;
    for (auto i : myGrid_jacobi_3._name_selection){
        if(!i.assignment_status){
            Boundary boundary_jacobi_3(boundaries[j], i , myGrid_jacobi_3, temps[j]);
            j++;
        }
    }



    int numberOfIterations {1000};
    double min_residual {1e-6};

    auto start = std::chrono::high_resolution_clock::now();
    Solver solver_jacobi_1(myGrid_jacobi_1, method_j);
	solver_jacobi_1.iterate(numberOfIterations, min_residual); 
    auto end_1 = std::chrono::high_resolution_clock::now();
    writeCSV("../outputs/Test2_temperatures_jacobi_1.csv", myGrid_jacobi_1.gridPoints);
    // Calculate the duration of the code execution
    std::chrono::duration<double> duration_1 = end_1 - start;
    // Output the duration in seconds
    std::cout << "Time taken: " << duration_1.count() << " seconds for dx = " << dx_1 << std::endl;



    Solver solver_jacobi_2(myGrid_jacobi_2, method_j);
	solver_jacobi_2.iterate(numberOfIterations, min_residual);
    auto end_2 = std::chrono::high_resolution_clock::now(); 
    writeCSV("../outputs/Test2_temperatures_jacobi_2.csv", myGrid_jacobi_2.gridPoints);
    std::chrono::duration<double> duration_2 = end_2 - end_1;
    std::cout << "Time taken: " << duration_2.count() << " seconds for dx = " << dx_2 << std::endl;
    
    Solver solver_jacobi_3(myGrid_jacobi_3, method_j);
	solver_jacobi_3.iterate(numberOfIterations, min_residual); 
    auto end_3 = std::chrono::high_resolution_clock::now();
    writeCSV("../outputs/Test2_temperatures_jacobi_3.csv", myGrid_jacobi_3.gridPoints);
    std::chrono::duration<double> duration_3 = end_3 - end_2;
    std::cout << "Time taken: " << duration_3.count() << " seconds for dx = " << dx_3 << std::endl;    
    std::cout << "Test is done! - The plots and the time can be compared for efficient mesh settings!!\n";
}




int main() {
    // setting the precision to 3 decimal to show more organized
    std::cout.precision(5);
    std::cout.setf(std::ios::fixed);

    std::string answer;
    std::cout << "Do you want to run the tests or continue with the pde solver?\n(test or program)\n";
    std::cin >> answer;
    if (answer == "test")
    {
        test1();
        test2(); // visual comparison can be observed
    }
    else if(answer == "program"){
        /* NOTE THAT:  A good example
                            Dimensions -> x = 1.0    -> y = 1.0 -> dx = 0.1             ||
                            Topwall    -> Convection -> h = 40  -> k = 1 -> T_inf = 300 ||
                            BottomWall -> Convection -> h = 50  -> k = 1 -> T_inf = 400 ||
                            LeftWall   -> Convection -> h = 60  -> k = 1 -> T_inf = 200 ||
                            RightWall  -> Dirichlet  -> T = 300                         ||
                            Solver Method -> jacobi 

                      */
        std::cout <<"\n*-----------------------------------------------------*\n"
        << "This is a PDE solver for 2D Steady State Heat Transfer!\n" 
        << "\nUsing this code, a 2D heat transfer equation can be solved\nfor various boundary conditions using 2 different numerical methods.\n";

        std::cout << "\n Simple Domain in the below:\n";
        std::cout << "\n          Top wall\n          --------\n          |      |\nLeft Wall |      | Right Wall\n          |      |\n          --------\n         Bottom Wall\n";
    
        double x,y,dx,dy;

        std::cout << "\nPlease first enter the dimensions (x, y) of rectangular domain and the size of each step (dx)\nNote: In this solver dx corresponds to increment in both x and y direction (dx = dy)\n";
        std::cout << "\nx: ";
        std::cin >> x;
        std::cout << "\ny: ";
        std::cin >> y;
        std::cout << "\ndx: ";
        std::cin >> dx;
        
        // x = 1.0;
        // y = 2.0;
        // dx = 0.2;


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
        std::cout << "\nMaximum number of iterations\n";
        std::cin >> numberOfIterations;
        // numberOfIterations = 1e5;
        
        double min_residual;
        std::cout << "\nMinimum Residual\n";
        std::cin >> min_residual;
        // min_residual = 1e-6;

        solver.iterate(numberOfIterations, min_residual);
        
        
        
        
        auto end = std::chrono::high_resolution_clock::now();

        // Calculate the duration of the code execution
        std::chrono::duration<double> duration = end - start;

        // Output the duration in seconds
        std::cout << "Time taken: " << duration.count() << " seconds" << std::endl;

        
        
        writeCSV("../outputs/UserOutputTemperature.csv", myGrid.gridPoints);
    }
    

}
