#pragma once

#include <vector>
#include <array>
#include <chrono>

#include <joint_class.h>
#include <scp_class.h>
#include <rclcpp/rclcpp.hpp>

using namespace std::chrono;


class snake_controller : public rclcpp::Node
{
    private:
        rclcpp::Publisher<std_msgs::msg::Float64MultiArray >::SharedPtr joint_ref_pub;
        rclcpp::TimerBase::SharedPtr timer_;

        int number_of_links;
        int number_of_joints;
        std::vector<SCP> shape_curve_points;

        std::vector<joint> joints;

        double s_head;
        double s_end;
        std::vector<double> shape_curve_paramaters;

        std::vector<std::array<double, 2>> delta_GS;
        std::vector<std::array<double, 2>> alpha_GS;

        double d_shead;
        

    public:
        snake_controller(rclcpp::NodeOptions, int number_of_links);
        ~snake_controller();
        std::array<double, 2> bezier_point(int i, double s);
        std::array<double, 2> shape_curve_point(double s);
        std::array<double, 2> intermediate_point(int i);
        void updatePhi();

        void shift_shape_curve_params();
        void update_reference_angles();
        void extend_shape_curve();

        void publish();
};