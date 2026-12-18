#pragma once

class SCP
{
private:
    double x; // Global x position                     [m]
    double y; // Global y position  [m]

    // SCP frame parameters
    double psi = 0; // Global angle between x_scp and the global  axis       [rad]
    double alpha;   // Shape curvetangent at pointrelative to SCP frame      [rad]

public:
    SCP(double x, double y, double psi);
    SCP() : x(0.0), y(0.0), psi(0.0) {}
    ~SCP();

    double get_x() { return this->x; }
    double get_y() { return this->y; }
    double get_psi() { return this->psi; }

    void set_x(double new_value) { this->x = new_value; }
    void set_y(double new_value) { this->y = new_value; }
    void set_psi(double new_value) { this->psi = new_value; }
};

SCP::SCP(double x, double y, double psi)
{
    this->x = x;
    this->y = y;
    this->psi = psi;
}

SCP::~SCP()
{
}