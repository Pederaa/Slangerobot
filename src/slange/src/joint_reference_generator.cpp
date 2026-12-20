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
        
        RCLCPP_INFO(this->get_logger(), "A");

        s_head_sub_ = this->create_subscription<std_msgs::msg::Float32>(
            "s_head", 10,
            std::bind(&joint_reference_generator::s_head_callback, this, std::placeholders::_1)
        );
    
        RCLCPP_INFO(this->get_logger(), "Starting joint_reference_generator");

        RCLCPP_INFO(this->get_logger(), "B");

        for (size_t i=0; i<this->ledd_number; i++){
            this->shape_curve_paramaters.push_back(static_cast<float>(i));
        }
        RCLCPP_INFO(this->get_logger(), "C");

        this->ledd_number = ledd_number;
        timer_=this->create_wall_timer(33ms,std::bind(&joint_reference_generator::publish,this));
}

joint_reference_generator::~joint_reference_generator(){}

float get_angle_at_point(SCP P0, SCP P1, SCP P2, float s){
    float x_dot = -2*(1-s)*P0.get_x() + 2*(1-2*s)*P1.get_x() + 2*s*P2.get_x();
    float y_dot = -2*(1-s)*P0.get_y() + 2*(1-2*s)*P1.get_y() + 2*s*P2.get_y();

    return atan2(y_dot, x_dot);
}


void joint_reference_generator::publish(){
    trajectory_msgs::msg::JointTrajectory msg;
    trajectory_msgs::msg::JointTrajectoryPoint point;

    // for (size_t i = 1; i < this->shape_curve_paramaters.size(); i++){
    //     if (i > this->ledd_number){
    //         break;
    //     }
        
    //     msg.joint_names.push_back("j" + std::to_string(i) + "_to_act");
    //     point.positions.push_back(0.0);
    // }

    for (size_t i = 1; i < this->shape_curve_points.size(); i++){
        if (i > this->shape_curve_paramaters.size()-1){
            break;
        }
        // RCLCPP_INFO(this->get_logger(), "B");
        // RCLCPP_INFO(this->get_logger(), "Value %i is %i", );
        // RCLCPP_INFO(this->get_logger(), "V");

        float s_value = this->shape_curve_paramaters.at(i-1);
        int k = floor(s_value);
        SCP P0 = this->get_shape_curve_point(k);
        SCP P1 = this->get_intermediate_point(k);
        SCP P2 = this->get_shape_curve_point(k+1);
        float s_rest = s_value - k;
        float theta_i = get_angle_at_point(P0, P1, P2, s_rest);

        P0 = this->get_shape_curve_point(k+1);
        P1 = this->get_intermediate_point(k+1);
        P2 = this->get_shape_curve_point(k+2);
        float theta_ip1 = get_angle_at_point(P0, P1, P2, s_rest);
        
        float phi_ref = theta_i - theta_ip1;

        msg.joint_names.push_back("j" + std::to_string(i) + "_to_act");
        point.positions.push_back(phi_ref);
        //point.positions.push_back(0.8*sin(0.05*time - 0.3*i));
        RCLCPP_INFO(this->get_logger(), "C");

    }

    this->time += 1;
    point.time_from_start = rclcpp::Duration::from_seconds(0.05);
    msg.points.push_back(point);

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
    RCLCPP_INFO(this->get_logger(), "oldsize = %ld", msg.list.size());

    RCLCPP_INFO(this->get_logger(), "E");
    this->shape_curve_points.clear();
    this->shape_curve_points.reserve(msg.list.size());

    for (unsigned long int i=0; i<msg.list.size(); i++){
        auto p = msg.list[i];
        // RCLCPP_INFO(this->get_logger(), "New SCP-point: (x=%f, y=%f, psi=%f)", p.pos.x, p.pos.y, p.psi);
        this->shape_curve_points.emplace_back(SCP(p.pos.x, p.pos.y, p.psi));
    }
    RCLCPP_INFO(this->get_logger(), "newsize = %ld", this->shape_curve_points.size());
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


SCP joint_reference_generator::get_intermediate_point(int i){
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

    SCP intermediate_point(
        P_ix + s*cos(psi_i + alpha_i), 
        P_iy + s*sin(psi_i + alpha_i),
        0
    );

    return intermediate_point;
}

SCP joint_reference_generator::get_shape_curve_point(float s){
    if (s < 0 || s > this->shape_curve_points.size()){ //Erstatt med SCP
         throw std::invalid_argument("s > max s");
    }

    int k = floor(s);

    if (s == 10){
        return this->bezier_point(10-2, 1.0);
    }

    return this->bezier_point(k, s-k);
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

SCP joint_reference_generator::bezier_point(int i, double s){
    SCP P_ii1 = this->get_intermediate_point(i+s);

    // std::array point = {
    //     std::pow(1-s, 2)*this->shape_curve_points[i].get_x() + 2*(1-s)*s*P_ii1[0] + std::pow(s, 2)*(this->shape_curve_points[i+1].get_x()),
    //     std::pow(1-s, 2)*this->shape_curve_points[i].get_y() + 2*(1-s)*s*P_ii1[1] + std::pow(s, 2)*(this->shape_curve_points[i+1].get_y())
    // };

    return P_ii1;
}