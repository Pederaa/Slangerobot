#pragma once

#include <cmath>

class SCP
{
private:
    float x; // Global x position                     [m]
    float y; // Global y position  [m]

    // SCP frame parameters
    float psi = 0; // Global angle between x_scp and the global  axis       [rad]
    float alpha;   // Shape curvetangent at pointrelative to SCP frame      [rad]

public:
    SCP(float x, float y, float alpha);
    SCP() : x(0.0), y(0.0), alpha(0.0) {}
    ~SCP();

    float get_x() { return this->x; }
    float get_y() { return this->y; }
    float get_psi() { return this->psi; }
    float get_alpha() { return this->alpha; }

    void set_x(float new_value) { this->x = new_value; }
    void set_y(float new_value) { this->y = new_value; }
    void set_psi(float new_value) { this->psi = new_value; }
    void set_alpha(float new_value) { this->alpha = new_value; }

    std::tuple<float, float> rotate_point_aruond_psi(float psi);
};

SCP::SCP(float x, float y, float alpha)
{
    this->x = x;
    this->y = y;
    this->psi = alpha;
}

SCP::~SCP()
{
}

std::tuple<float, float> SCP::rotate_point_aruond_psi(float psi){
    float new_x =  cos(psi)*this->get_x() - sin(psi)*this->get_y();
    float new_y =  sin(psi)*this->get_x() + cos(psi)*this->get_y();

    std::cout << new_x << "\t" << new_y << "\n";

    return {new_x, new_y};
}