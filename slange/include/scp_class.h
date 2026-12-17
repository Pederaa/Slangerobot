class SCP
{
private:
    double x;       // Global x position                     [m]
    double y;       // Global y position                     [m]
    double psi;     // Global angle between x_scp and x axis [rad]
    double theta;   // Orientation in the global frame       [rad]
    double alpha;   // Shape curvetangent at point           [rad]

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