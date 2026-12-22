#include <rclcpp/rclcpp.hpp>
// #include <geometry_msgs/msg/quaternion.hpp>
// #include <sensor_msgs/msg/joint_state.hpp>
#include <std_msgs/msg/float32.hpp>
#include <trajectory_msgs/msg/joint_trajectory.hpp>
#include <scp_class.h>
#include <custom_rosmessages/msg/scp.hpp>

// #include <tf2_ros/transform_broadcaster.h>
// #include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>
#include <cmath>
#include <thread>
#include <chrono>
#include <string>
#include <cstddef>

#include <joint_reference_generator.h>

using namespace std::chrono;

joint_reference_generator::joint_reference_generator(rclcpp::NodeOptions options, int ledd_number) : rclcpp::Node("joint_reference_generator", options){
        joint_pub_ = this->create_publisher<trajectory_msgs::msg::JointTrajectory>("joint_target_angle", 10);

        shape_curve_point_sub_ = this->create_subscription<custom_rosmessages::msg::SCPList>(
            "shape_curve_point", 10,
            std::bind(&joint_reference_generator::shape_curve_point_callback, this, std::placeholders::_1)
        );
        
        s_head_sub_ = this->create_subscription<std_msgs::msg::Float32>(
            "s_head", 10,
            std::bind(&joint_reference_generator::s_head_callback, this, std::placeholders::_1)
        );
    
        for (size_t i=0; i<this->ledd_number; i++){
            this->shape_curve_paramaters.push_back(static_cast<float>(i));
        }
        this->ledd_number = ledd_number;
        timer_=this->create_wall_timer(33ms,std::bind(&joint_reference_generator::publish,this));
}

joint_reference_generator::~joint_reference_generator(){}

float get_angle_at_point(SCP P0, SCP P1, SCP P2, float s){
    float x_dot = -2*(1-s)*P0.get_x() + 2*(1-2*s)*P1.get_x() + 2*s*P2.get_x();
    float y_dot = -2*(1-s)*P0.get_y() + 2*(1-2*s)*P1.get_y() + 2*s*P2.get_y();

    return atan2(y_dot, x_dot);
}


float wrap_2pi(float value_to_wrap){
    float pi = 3.1415;
    while (value_to_wrap > pi){
        value_to_wrap -= 2*pi;
    }
    while (value_to_wrap < -pi){
        value_to_wrap += 2*pi;
    }

    return value_to_wrap;
}


void joint_reference_generator::publish(){
    trajectory_msgs::msg::JointTrajectory msg;
    trajectory_msgs::msg::JointTrajectoryPoint phi_ref_points;

    // for (size_t i = 1; i < this->shape_curve_paramaters.size(); i++){
    //     if (i > this->ledd_number){
    //         break;
    //     }
        
    //     msg.joint_names.push_back("j" + std::to_string(i) + "_to_act");
    //     phi_ref_points.positions.push_back(0.0);
    // }

    for (size_t i = 1; i < this->shape_curve_points.size(); i++){
        if (i > this->shape_curve_paramaters.size()-1){
            break;
        }

        float s_value = this->shape_curve_paramaters.at(i-1);
        int k = floor(s_value);
        SCP P0 = this->get_shape_curve_point(k);
        SCP P2 = this->get_shape_curve_point(k+1);
        SCP P1 = this->get_intermediate_point(P0, P2);

        float s_rest = s_value - k;
        float theta_i = get_angle_at_point(P0, P1, P2, s_rest);

        P0 = this->get_shape_curve_point(k+1);
        P2 = this->get_shape_curve_point(k+2);
        P1 = this->get_intermediate_point(P0, P2);
        float theta_ip1 = get_angle_at_point(P0, P1, P2, s_rest);
        
        float phi_ref = wrap_2pi(theta_i - theta_ip1);
        // RCLCPP_INFO(this->get_logger(), "P0: (x=%f, y=%f, alpha=%f)", P0.get_x(), P0.get_y(), P0.get_alpha());
        // RCLCPP_INFO(this->get_logger(), "P1: (x=%f, y=%f, alpha=%f)", P1.get_x(), P1.get_y(), P1.get_alpha());
        // RCLCPP_INFO(this->get_logger(), "P2: (x=%f, y=%f, alpha=%f)", P2.get_x(), P2.get_y(), P2.get_alpha());

        msg.joint_names.push_back("j" + std::to_string(i) + "_to_act");
        phi_ref_points.positions.push_back(phi_ref);
        //phi_ref_points.positions.push_back(0.8*sin(0.05*time - 0.3*i));
    }

    this->time += 1;
    phi_ref_points.time_from_start = rclcpp::Duration::from_seconds(0.05);
    msg.points.push_back(phi_ref_points);

    this->joint_pub_->publish(msg);
}

int main(int argc, char * argv[]){
    int snake_len = 15;
    for (int i=0; i<argc; i++){
        if (std::string(argv[i]) == "snake_len"){
            snake_len = atoi(argv[i+1]);
        }
    }
    rclcpp::init(argc,argv);
    rclcpp::spin(std::make_shared<joint_reference_generator>(rclcpp::NodeOptions(), snake_len));
    rclcpp::shutdown();
    return 0;
}

void joint_reference_generator::shape_curve_point_callback(const custom_rosmessages::msg::SCPList &msg){
    this->shape_curve_points.clear();
    this->shape_curve_points.reserve(msg.list.size());

    for (unsigned long int i=0; i<msg.list.size(); i++){
        auto p = msg.list[i];
        this->shape_curve_points.emplace_back(SCP(p.pos.x, p.pos.y, p.alpha));
    }
}

void joint_reference_generator::s_head_callback(const std_msgs::msg::Float32 &msg){
    const double s = msg.data;
    if (this->s_head_received_){
        for (auto &param : this->shape_curve_paramaters){
            param += s - this->s_head_prev_;
        }
    }
    s_head_prev_ = s;
    this->s_head_received_ = true;
}


SCP joint_reference_generator::get_intermediate_point(SCP P0, SCP P2){
    if (P0.get_psi() + P0.get_alpha() -(P2.get_psi() + P2.get_alpha()) <= 0.005){
        
        return SCP(
        (P0.get_x() + P2.get_x())/2, 
        (P0.get_y() + P2.get_y())/2,
        0
        );
    }

    //double s = (P2.get_y() - P0.get_y() + tan(P2.get_psi() + P2.get_alpha())*(P0.get_x() - P2.get_x()))/(sin(P0.get_psi() + P0.get_alpha()) - cos(P0.get_psi() + P0.get_alpha())*tan(P2.get_psi() + P2.get_alpha()));

    float num = P2.get_y() - P0.get_y() + tan(P2.get_psi() + P2.get_alpha())*(P0.get_x() - P2.get_x());
    float den = sin(P0.get_psi() + P0.get_alpha()) - cos(P0.get_psi() + P0.get_alpha())*tan(P2.get_psi() + P2.get_alpha());

    float s = num/den;

    SCP intermediate_point(
        P0.get_x() + s*cos(P0.get_psi() + P0.get_alpha()), 
        P0.get_y() + s*sin(P0.get_psi() + P0.get_alpha()),
        0
    );

    SCP intermediate_point2(
        P2.get_x() + s*cos(P2.get_psi() + P2.get_alpha()), 
        P2.get_y() + s*sin(P2.get_psi() + P2.get_alpha()),
        0
    );

    return intermediate_point;
}

SCP joint_reference_generator::get_shape_curve_point(float s){
    if (s < 0 || s > this->shape_curve_points.size()){ //Erstatt med SCP
         throw std::invalid_argument("s > max s");
    }

    int k = floor(s);
    return this->shape_curve_points.at(k);

    // return this->bezier_point(k, s-k);
}

// void snake_controller::updatePhi(){
//     for (int i=0; i<this->joints.size()-1; i++){
//         this->joints[i].set_phi(this->joints[i+1].get_theta() - this->joints[i].get_theta());
//     }
// }

// void joint_reference_generator::shift_shape_curve_params(){
//     for(size_t i=0; i<this->shape_curve_paramaters.size(); i++){
//         shape_curve_paramaters[i] += 0.6;
//     }
// }

// SCP joint_reference_generator::bezier_point(int i, double s){
//     SCP P_ii1 = this->get_intermediate_point(i+s);

//     // std::array phi_ref_points = {
//     //     std::pow(1-s, 2)*this->shape_curve_points[i].get_x() + 2*(1-s)*s*P_ii1[0] + std::pow(s, 2)*(this->shape_curve_points[i+1].get_x()),
//     //     std::pow(1-s, 2)*this->shape_curve_points[i].get_y() + 2*(1-s)*s*P_ii1[1] + std::pow(s, 2)*(this->shape_curve_points[i+1].get_y())
//     // };

//     return P_ii1;
// }