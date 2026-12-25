#pragma once

#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float32.hpp>
#include <visualization_msgs/msg/marker.hpp>
#include <std_msgs/msg/float32.hpp>

#include <custom_rosmessages/msg/scp_list.hpp>

class shape_curve_visualizer : public rclcpp::Node{
    private:
        rclcpp::Subscription<custom_rosmessages::msg::SCPList>::SharedPtr shape_curve_point_sub_;
        rclcpp::Subscription<std_msgs::msg::Float32>::SharedPtr shead_sub_;
        rclcpp::Publisher<visualization_msgs::msg::Marker>::SharedPtr marker_pub_;

        void points_update(const custom_rosmessages::msg::SCPList &msg);
        void s_head_update(const std_msgs::msg::Float32 &msg);

        float current_shead = 0.0;


    public:
        shape_curve_visualizer(rclcpp::NodeOptions options) : rclcpp::Node("shape_curve_visualizer", options){
            shape_curve_point_sub_ = this->create_subscription<custom_rosmessages::msg::SCPList>(
                "shape_curve_point", 10,
                std::bind(&shape_curve_visualizer::points_update, this, std::placeholders::_1)
            );

            shead_sub_ = this->create_subscription<std_msgs::msg::Float32>(
                "s_head", 10,
                std::bind(&shape_curve_visualizer::s_head_update, this, std::placeholders::_1)
            );

            marker_pub_ = this->create_publisher<visualization_msgs::msg::Marker>("shape_curve_markers", 10);
        }

        ~shape_curve_visualizer(){};
};