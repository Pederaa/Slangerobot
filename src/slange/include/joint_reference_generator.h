#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/quaternion.hpp>
#include <sensor_msgs/msg/joint_state.hpp>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>
#include <cmath>
#include <thread>
#include <chrono>
#include <vector>

#include <scp_class.h>

class joint_reference_generator : public rclcpp::Node
{
    private:
        rclcpp::Publisher<trajectory_msgs::msg::JointTrajectory>::SharedPtr joint_pub_;
        rclcpp::TimerBase::SharedPtr timer_;

        double t = 0.0;
        double angle = 0.0;
        double time = 0.0;

        double theta;   // Current orientation of the snake robot                       [rad]

        double angle_inc = 0.005;
        int ledd_number=15;
        std::vector<SCP> shape_curve_points;
        std::vector<double> shape_curve_paramaters;

    public:
        joint_reference_generator(rclcpp::NodeOptions options, int ledd_number);
        ~joint_reference_generator();

        void publish();
        std::array<SCP, 2> bezier_point(int i, double s);
        std::array<SCP, 2> joint_reference_generator::get_intermediate_point(int i);
        std::array<SCP, 2> joint_reference_generator::shape_curve_point(double s);
        void joint_reference_generator::shift_shape_curve_params();

};
