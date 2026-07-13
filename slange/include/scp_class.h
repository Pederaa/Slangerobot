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

    double getX(){return this->x;}
    double getY(){return this->y;}
    double getPsi(){return this->psi;}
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