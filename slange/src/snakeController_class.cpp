#include <vector>
#include <array>
#include <cmath>
#include <stdexcept>

#include <snakeController_class.h>

snakeController::snakeController(int numberOfLinks)
{
    this->numberOfLinks = numberOfLinks;
    this->numberOfJoints = numberOfLinks -1;

    std::array<double, 2> a = {1.2, 2.3};
    std::array<double, 2> b = {4.5, 6.7};
    std::array<double, 2> c = {8.9, 10};

    this->SCPpoints.push_back(a);
    this->SCPpoints.push_back(b);
    this->SCPpoints.push_back(c);
}

snakeController::~snakeController()
{
}

std::array<double, 2> snakeController::bezier_point(int i, double s){
    std::array<double, 2> P_ii1 = this->intermediate_point(i);

    std::array point = {
        std::pow(1-s, 2)*this->SCPpoints[i][0] + 2*(1-s)*s*P_ii1[0] + std::pow(s, 2)*(this->SCPpoints[i+1][0]),
        std::pow(1-s, 2)*this->SCPpoints[i][1] + 2*(1-s)*s*P_ii1[1] + std::pow(s, 2)*(this->SCPpoints[i+1][1])
    };
    
    return point;
}

std::array<double, 2> snakeController::intermediate_point(int i){
    double P_ix = this->SCPpoints[i][0];
    double P_iy = this->SCPpoints[i][1];
    double P_i1x = this->SCPpoints[i+1][0];
    double P_i1y = this->SCPpoints[i+1][1];

    double phi_i = 1;
    double alpha_i = 1;

    double phi_i1 = 0.5;
    double alpha_i1 = 0.5;

    if (phi_i + alpha_i -(phi_i1 + alpha_i1) <= 0.005){
        throw std::invalid_argument("phi_i + alpha_i = phi_i+1 + alpha_i+1");
    }

    double s = (P_i1y - P_iy + tan(phi_i1 + alpha_i1)*(P_ix - P_i1x))/(sin(phi_i + alpha_i) - cos(phi_i + alpha_i)*tan(phi_i1 + alpha_i1));

    std::array<double, 2> intermediate_point = {
        P_ix + s*cos(phi_i + alpha_i), 
        P_iy + s*sin(phi_i + alpha_i)
    };

    return intermediate_point;
}