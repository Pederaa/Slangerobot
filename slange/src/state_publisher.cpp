#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/quaternion.hpp>
#include <sensor_msgs/msg/joint_state.hpp>
#include <tf2_ros/transform_broadcaster.h>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>
#include <cmath>
#include <thread>
#include <chrono>

#include <state_publisher.h>

using namespace std::chrono;

state_publisher::state_publisher(rclcpp::NodeOptions options=rclcpp::NodeOptions())
{
    Node("state_publisher", options){
        joint_pub_ = this->create_publisher<sensor_msgs::msg::JointState>("joint_states",10);
        broadcaster = std::make_shared<tf2_ros::TransformBroadcaster>(this);
        RCLCPP_INFO(this->get_logger(),"Starting state publisher");

        timer_=this->create_wall_timer(33ms,std::bind(&StatePublisher::publish,this));
    }
}

void state_publisher::publish(){
    RCLCPP_INFO_THROTTLE(this->get_logger(), *this->get_clock(), 1000, "Publishing joint state");
}

int main(int argc, char * argv[]){
    rclcpp::init(argc,argv);
    rclcpp::spin(std::make_shared<state_publisher>());
    rclcpp::shutdown();
    return 0;
}