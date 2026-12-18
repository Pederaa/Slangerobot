#include <rclcpp/rclcpp.hpp>
#include <shape_curve_manager.h>

#include <chrono>

using namespace std::chrono;

shape_curve_manager::shape_curve_manager(rclcpp::NodeOptions options) : rclcpp::Node("shape_curve_manager", options){
    shape_curve_point_pub_ = this->create_publisher<std_msgs::msg::Float32MultiArray>("shape_curve_point", 10);
    shape_curve_angle_pub_ = this->create_publisher<std_msgs::msg::Float32MultiArray>("shape_curve_angle", 10);

    s_head_pub_ = this->create_publisher<std_msgs::msg::Float32>("s_head", 10);

    timer_ = this->create_wall_timer(33ms,std::bind(&shape_curve_manager::publish,this));
}

shape_curve_manager::~shape_curve_manager(){}

void shape_curve_manager::publish(){
    std_msgs::msg::Float32MultiArray shape_curve_point_msg;
    std_msgs::msg::Float32MultiArray shape_curve_angle_msg;
    std_msgs::msg::Float32 s_head_msg;

    

    // Publish s_head
    this->shead_current += 33E-3*this->vel;
    s_head_msg.data = shead_current;
    this->s_head_pub_->publish(s_head_msg);
}

int main(int argc, char * argv[]){
    rclcpp::init(argc,argv);
    rclcpp::spin(std::make_shared<shape_curve_manager>(rclcpp::NodeOptions()));
    rclcpp::shutdown();
    return 0;
}