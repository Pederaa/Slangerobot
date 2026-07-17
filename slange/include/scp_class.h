#pragma once

class SCP
{
private:
    double x;
    double y;
    double psi;
    double theta;
    double alpha;

public:
    SCP(double x, double y, double psi);
    ~SCP();

    double get_x(){return this->x;}
    double get_y(){return this->y;}
    double get_psi(){return this->psi;}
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