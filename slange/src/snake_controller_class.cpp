#include <vector>
#include <array>
#include <cmath>
#include <stdexcept>

#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float64_multi_array.hpp>

#include <snake_controller_class.h>
#include <scp_class.h>

snake_controller::snake_controller(rclcpp::NodeOptions options, int number_of_links) : rclcpp::Node("state_publisher", options)
{
    joint_ref_pub = this->create_publisher<std_msgs::msg::Float64MultiArray>("/joint/reference_values", 10);

    this->number_of_links = number_of_links;
    this->number_of_joints = number_of_links -1;

    this->d_shead = 4;

    this->shape_curve_points = {
        SCP(3/2, 1, 1),
        SCP(3/2, 1, 0),
        SCP(3/2, -1, -1),
        SCP(3/2, -1, 0)
    };

    timer_=this->create_wall_timer(1ms,std::bind(&snake_controller::publish,this));
}

snake_controller::~snake_controller()
{
}

void snake_controller::publish(){
    std_msgs::msg::Float64MultiArray msg;

    for (long unsigned int i=0; i<joints.size(); i++){
        msg.data.at(i) = joints[i].get_phi();
    }

    this->joint_ref_pub->publish(msg);
}

std::array<double, 2> snake_controller::bezier_point(int i, double s){
    std::array<double, 2> P_ii1 = this->intermediate_point(i);

    std::array point = {
        std::pow(1-s, 2)*this->shape_curve_points[i].get_x() + 2*(1-s)*s*P_ii1[0] + std::pow(s, 2)*(this->shape_curve_points[i+1].get_x()),
        std::pow(1-s, 2)*this->shape_curve_points[i].get_y() + 2*(1-s)*s*P_ii1[1] + std::pow(s, 2)*(this->shape_curve_points[i+1].get_y())
    };

    return point;
}

std::array<double, 2> snake_controller::intermediate_point(int i){
    double P_ix = this->shape_curve_points[i].get_x();
    double P_iy = this->shape_curve_points[i].get_y();
    double P_i1x = this->shape_curve_points[i+1].get_x();
    double P_i1y = this->shape_curve_points[i+1].get_y();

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

std::array<double, 2> snake_controller::shape_curve_point(double s){
    if (s < 0 || s > 10){ //Erstatt med SCP
         throw std::invalid_argument("s > max s");
    }

    int k = floor(s);

    if (s == 10){
        return this->bezier_point(10-2, 1.0);
    }

    return this->bezier_point(k, s-k);
}

void snake_controller::updatePhi(){
    for (long unsigned int i=0; i<this->joints.size()-1; i++){
        this->joints[i].set_phi(this->joints[i+1].get_theta() - this->joints[i].get_theta());
    }
}

void snake_controller::shift_shape_curve_params(){
    this->s_head += d_shead;

    for(long unsigned int i=0; i<this->shape_curve_paramaters.size(); i++){
        shape_curve_paramaters[i] += d_shead;
    }

    this-> s_end += d_shead;
}

void snake_controller::update_reference_angles(){

    for(long unsigned int i=0; i<shape_curve_points.size()-1; i++){
        std::array<double, 2> a = this->shape_curve_point(shape_curve_paramaters[i]);
        std::array<double, 2> b = this->shape_curve_point(shape_curve_paramaters[i+1]);
        
        double phi_ref = atan2(b[1]-a[1], b[0]-a[0]);
        joints[i].set_phi_ref(phi_ref);
    }
}

void snake_controller::extend_shape_curve(){
    for (long unsigned int i=0; i<this->delta_GS.size(); i++){
        SCP P_last = shape_curve_points[-1];
        double psi_last = P_last.get_psi();
        
        std::array<std::array<double, 2>, 2> R;

        R[0][0]= cos(psi_last);
        R[0][1]= -sin(psi_last);
        R[1][0]= cos(psi_last);
        R[1][1]= sin(psi_last);

        SCP P_new(
            P_last.get_x() + R[0][0]*delta_GS[i][0] + R[0][0]*delta_GS[i][0],
            P_last.get_y() + R[1][0]*delta_GS[i][0] + R[1][0]*delta_GS[i][0],
            P_last.get_psi()
        );
    }
}

int main(int argc, char * argv[]){
    rclcpp::init(argc,argv);
    rclcpp::spin(std::make_shared<snake_controller>(rclcpp::NodeOptions(), 10));
    rclcpp::shutdown();
    return 0;
}