#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/quaternion.hpp>
#include <sensor_msgs/msg/joint_state.hpp>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>
#include <cmath>
#include <thread>
#include <chrono>
#include <vector>

#include <std_msgs/msg/float32.hpp>
#include <custom_rosmessages/msg/scp_list.hpp>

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

        rclcpp::Subscription<custom_rosmessages::msg::SCPList>::SharedPtr shape_curve_point_sub_;
        rclcpp::Subscription<std_msgs::msg::Float32>::SharedPtr s_head_sub_;

        void shape_curve_point_callback(const custom_rosmessages::msg::SCPList &msg);
        void s_head_callback(const std_msgs::msg::Float32 &msg);
        void shift_shape_curve_params(double delta);

        double s_head_prev_ = 0.0;
        bool s_head_received_ = false;

    public:
        joint_reference_generator(rclcpp::NodeOptions options, int ledd_number);
        ~joint_reference_generator();

        void publish();
        SCP bezier_point(int i, double s);
        SCP get_intermediate_point(int i);
        SCP shape_curve_point(double s);
        void shift_shape_curve_params();

};
