// libraries used here
#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <string>
#include <array>
#include <iomanip>
#include <cmath>



std::vector<std::vector<double>> analyticalSolution(double dx, double W, double L, double T_1, double T_2) {
    double Nx = L/dx + 1;
    double Ny = W/dx + 1;
    std::cout.precision(3);
    std::cout.setf(std::ios::fixed);

    const double pi = 3.141592653589793;
    int i,j;

    std::vector<std::vector<double>> theta(Nx, std::vector<double>(Ny,0));
    std::vector<std::vector<double>> T(Nx, std::vector<double>(Ny,0));
    std::vector<double> x(Nx);
    for (i=0; i<Nx; i++){
        x[i] = i*dx;
    }
    std::vector<double> y(Ny);
    for (i=0; i<Ny; i++){
        y[i] = i*dx;
    }

    double sum,temp;
    // analytical solution
    for (i=0;i<Nx;i++){
        for (j=0;j<Ny;j++){
            sum = 0; 
            temp = 0;
            for (int n=1;n<100;n+=2){
                sum = ((pow(-1,n+1)+1)/static_cast<double>(n))*sin(n*pi*x[i]/L)*sinh(n*pi*y[j]/L)/sinh(n*pi*W/L) + sum;
                // cout<<"sum: "<<sum<<endl;
            }           
            // cout<<"sum: "<<sum<<endl;
            sum *= 2/pi;
            // cout<<"aftersum: "<<sum<<endl;
            theta[i][j] = sum;
            temp = sum*(T_1 - T_2) + T_2;
            T[i][j] = temp;
        }
    }
    // print temperature after analytical solution
    // std::cout<<"Temperature values analytical solution: \n";
    // for (i=0;i<Nx;i++){
    //     for (j=0;j<Ny;j++){
    //         std::cout<<T[i][j]<<"\t\t";
    //     }
    //     std::cout<<std::endl;
    // }
    return T;
}
