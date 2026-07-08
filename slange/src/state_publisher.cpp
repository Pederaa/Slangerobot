#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/quaternion.hpp>
#include <sensor_msgs/msg/joint_state.hpp>
#include <tf2_ros/transform_broadcaster.h>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>
#include <cmath>
#include <thread>
#include <chrono>
#include <string>

#include <state_publisher.h>

using namespace std::chrono;

state_publisher::state_publisher(rclcpp::NodeOptions options, int ledd_number) : rclcpp::Node("state_publisher", options){
        joint_pub_ = this->create_publisher<sensor_msgs::msg::JointState>("joint_states",10);
        broadcaster = std::make_shared<tf2_ros::TransformBroadcaster>(this);

        this->ledd_number = ledd_number;

        RCLCPP_INFO(this->get_logger(),"Starting state publisher");

        timer_=this->create_wall_timer(33ms,std::bind(&state_publisher::publish,this));
    }

state_publisher::~state_publisher(){}


void state_publisher::publish(){
    // geometry_msgs::msg::TransformStamped t;
    sensor_msgs::msg::JointState joint_state;

    const auto ts = this->get_clock()->now();
    joint_state.header.stamp = ts;

    std::vector<std::string> joint_state_names(this->ledd_number);
    std::vector<double> joint_state_positions(this->ledd_number);

    joint_state_names.at(0) = "world_to_snake";
    joint_state_positions.at(0) = -sin(this->time*3);

    for (int i=1; i<this->ledd_number; i++){
        joint_state_names.at(i) = "j" + std::to_string(i) + "_to_act";

        joint_state_positions.at(i) = sin(this->time*3 - i);
    }

    this->time += 1;

    joint_state.name = joint_state_names;
    joint_state.position = joint_state_positions;

    // t.header.stamp = ts;

    // t.header.frame_id="odom";
    // t.child_frame_id="axis";

    // t.transform.translation.x=cos(this->angle);
    // t.transform.translation.y=-sin(this->angle);
    // t.transform.translation.z=0;

    // tf2::Quaternion q;

    // q.setRPY(0,0,this->angle);
    // t.transform.rotation.x=q.x();
    // t.transform.rotation.y=q.y();
    // t.transform.rotation.z=q.z();
    // t.transform.rotation.w=q.w();

    this->angle+=this->angle_inc;
    if (this->angle<-0.5 || this->angle>0.5){
        this->angle_inc *= -1;
    }

    // this->broadcaster->sendTransform(t);
    this->joint_pub_->publish(joint_state);

    RCLCPP_INFO_THROTTLE(this->get_logger(), *this->get_clock(), 1000, "Publishing joint state");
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