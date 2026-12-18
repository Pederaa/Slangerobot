#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float32_multi_array.hpp>
#include <std_msgs/msg/float32.hpp>

#include <scp_class.h>

class shape_curve_manager : public rclcpp::Node{
    private:
        rclcpp::Publisher<std_msgs::msg::Float32MultiArray>::SharedPtr shape_curve_point_pub_;
        rclcpp::Publisher<std_msgs::msg::Float32MultiArray>::SharedPtr shape_curve_angle_pub_;
        rclcpp::Publisher<std_msgs::msg::Float32>::SharedPtr s_head_pub_;

        rclcpp::TimerBase::SharedPtr timer_;

        float shead_current     = 0.0;
        float vel               = 0.2;      // Virtual snake propagation velocity. [m/s]

    public:
        shape_curve_manager(rclcpp::NodeOptions options);
        ~shape_curve_manager();
        void publish();


        // Lateral undulation movement
        // gait_segment = {
        //     SCP(3/2, 1, 1),
        //     SCP(3/2, 1, 0),
        //     SCP(3/2, -1, -1),
        //     SCP(3/2, -1, 0),
        // };

        // P = gait_segment;
};