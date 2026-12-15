#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/quaternion.hpp>
#include <sensor_msgs/msg/joint_state.hpp>
#include <std_msgs/msg/float64_multi_array.hpp>
#include <trajectory_msgs/msg/joint_trajectory.hpp>

#include <tf2_ros/transform_broadcaster.h>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>
#include <cmath>
#include <thread>
#include <chrono>
#include <string>

#include <state_publisher.h>

using namespace std::chrono;

state_publisher::state_publisher(rclcpp::NodeOptions options, int ledd_number) : rclcpp::Node("state_publisher", options){
        //joint_pub_ = this->create_publisher<std_msgs::msg::Float64MultiArray>("/link/angle/commands", 10);
        joint_pub_ = this->create_publisher<trajectory_msgs::msg::JointTrajectory>("joint_trajectory", 10);
        broadcaster = std::make_shared<tf2_ros::TransformBroadcaster>(this);

        this->ledd_number = ledd_number;

        RCLCPP_INFO(this->get_logger(),"Starting state publisher");

        timer_=this->create_wall_timer(33ms,std::bind(&state_publisher::publish,this));
    }

state_publisher::~state_publisher(){}


void state_publisher::publish(){
    trajectory_msgs::msg::JointTrajectory msg;
    trajectory_msgs::msg::JointTrajectoryPoint point;

    for (int i = 1; i < this->ledd_number; i++){
        msg.joint_names.push_back("j" + std::to_string(i) + "_to_act");
        point.positions.push_back(0.8*sin(0.05*time - 0.3*i));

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
    rclcpp::spin(std::make_shared<state_publisher>(rclcpp::NodeOptions(), snake_len));
    rclcpp::shutdown();
    return 0;
}