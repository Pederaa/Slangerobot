#pragma once

#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/quaternion.hpp>
#include <sensor_msgs/msg/joint_state.hpp>
#include <tf2_ros/transform_broadcaster.h>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>
#include <cmath>
#include <thread>
#include <chrono>

class state_publisher : public rclcpp::Node
{
    private:
        rclcpp::Publisher<std_msgs::msg::Float64MultiArray >::SharedPtr joint_pub_;
        std::shared_ptr<tf2_ros::TransformBroadcaster> broadcaster;
        rclcpp::TimerBase::SharedPtr timer_;

        double t = 0.0;
        double angle = 0.0;
        double time = 0.0;

        double angle_inc = 0.005;
        int ledd_number=15;

    public:
        state_publisher(rclcpp::NodeOptions options, int ledd_number);
        ~state_publisher();

        void publish();

};
