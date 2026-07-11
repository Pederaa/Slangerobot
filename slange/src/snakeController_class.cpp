#include <vector>
#include <array>
#include <cmath>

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
    double x = std::pow(1-s, 2)*this->SCPpoints[i][0] + 2*(1-s)*s*1 + std::pow(s, 2)*(this->SCPpoints[i+1][0]);
    double y = std::pow(1-s, 2)*this->SCPpoints[i][1] + 2*(1-s)*s*1 + std::pow(s, 2)*(this->SCPpoints[i+1][1]);

    std::array point = {x, y};
    return point;
}