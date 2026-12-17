#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/quaternion.hpp>
#include <sensor_msgs/msg/joint_state.hpp>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>
#include <cmath>
#include <thread>
#include <chrono>

class joint_reference_generator : public rclcpp::Node
{
    private:
        rclcpp::Publisher<trajectory_msgs::msg::JointTrajectory>::SharedPtr joint_pub_;
        rclcpp::TimerBase::SharedPtr timer_;

        double t = 0.0;
        double angle = 0.0;
        double time = 0.0;

        double angle_inc = 0.005;
        int ledd_number=15;

    public:
        joint_reference_generator(rclcpp::NodeOptions options, int ledd_number);
        ~joint_reference_generator();

        void publish();

};
