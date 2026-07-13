#include <vector>
#include <array>
#include <cmath>
#include <stdexcept>

#include <snakeController_class.h>
#include <scp_class.h>

snakeController::snakeController(int numberOfLinks)
{
    this->numberOfLinks = numberOfLinks;
    this->numberOfJoints = numberOfLinks -1;

    this->d_shead = 4;

    this->SCpoints = {
        {3/2, 1},
        {3/2, 1},
        {3/2, -1},
        {3/2, -1},
    };

    this->SCangles = {
        1, 0, -1, 0
    };
}

snakeController::~snakeController()
{
}

std::array<double, 2> snakeController::bezier_point(int i, double s){
    std::array<double, 2> P_ii1 = this->intermediate_point(i);

    std::array point = {
        std::pow(1-s, 2)*this->SCpoints[i].getX() + 2*(1-s)*s*P_ii1[0] + std::pow(s, 2)*(this->SCpoints[i+1].getX()),
        std::pow(1-s, 2)*this->SCpoints[i].getY() + 2*(1-s)*s*P_ii1[1] + std::pow(s, 2)*(this->SCpoints[i+1].getY())
    };

    return point;
}

std::array<double, 2> snakeController::intermediate_point(int i){
    double P_ix = this->SCpoints[i].getX();
    double P_iy = this->SCpoints[i].getY();
    double P_i1x = this->SCpoints[i+1].getX();
    double P_i1y = this->SCpoints[i+1].getY();

    double psi_i = 1;
    double alpha_i = 1;

    double psi_i1 = 0.5;
    double alpha_i1 = 0.5;

    if (psi_i + alpha_i -(psi_i1 + alpha_i1) <= 0.005){
        throw std::invalid_argument("psi_i + alpha_i = psi_i+1 + alpha_i+1");
    }

    double s = (P_i1y - P_iy + tan(psi_i1 + alpha_i1)*(P_ix - P_i1x))/(sin(psi_i + alpha_i) - cos(psi_i + alpha_i)*tan(psi_i1 + alpha_i1));

    std::array<double, 2> intermediate_point = {
        P_ix + s*cos(psi_i + alpha_i), 
        P_iy + s*sin(psi_i + alpha_i)
    };

    return intermediate_point;
}

std::array<double, 2> snakeController::shape_curve_point(double s){
    if (s < 0 || s > 10){ //Erstatt med SCP
         throw std::invalid_argument("s > max s");
    }

    int k = floor(s);

    if (s == 10){
        return this->bezier_point(10-2, 1.0);
    }

    return this->bezier_point(k, s-k);
}

void snakeController::updatePhi(){
    for (int i=0; i<this->joints.size()-1; i++){
        this->joints[i].setPhi(this->joints[i+1].getTheta() - this->joints[i].getTheta());
    }
}

void snakeController::shiftShapeCurveParams(){
    this->s_head += d_shead;

    for(int i=0; i<this->shapeCurveParamaters.size(); i++){
        shapeCurveParamaters[i] += d_shead;
    }

    this-> s_end += d_shead;
}

void snakeController::updateReferenceAngles(){

    for(int i=0; i<SCpoints.size()-1; i++){
        std::array<double, 2> a = this->shape_curve_point(shapeCurveParamaters[i]);
        std::array<double, 2> b = this->shape_curve_point(shapeCurveParamaters[i+1]);
        
        double phi_ref = atan2(b[1]-a[1], b[0]-a[0]);
        joints[i].setPhiRef(phi_ref);
    }
}

void snakeController::extendShapeCurve(){
    for (int i=0; i<this->delta_GS.size(); i++){
        SCP P_last = SCpoints[-1];
        double psi_last = P_last.getPsi();
        
        std::array<std::array<double, 2>, 2> R;

        R[0][0]= cos(psi_last);
        R[0][1]= -sin(psi_last);
        R[1][0]= cos(psi_last);
        R[1][1]= sin(psi_last);

        SCP P_new(
            P_last.getX() + R[0][0]*delta_GS[i][0] + R[0][0]*delta_GS[i][0],
            P_last.getY() + R[1][0]*delta_GS[i][0] + R[1][0]*delta_GS[i][0],
            P_last.getPsi()
        );
    }
}