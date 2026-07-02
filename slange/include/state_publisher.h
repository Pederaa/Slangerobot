#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/quaternion.hpp>
#include <sensor_msgs/msg/joint_state.hpp>
#include <tf2_ros/transform_broadcaster.h>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>
#include <cmath>
#include <thread>
#include <chrono>

class state_publisher
{
private:
    publish();
public:
    state_publisher(rclcpp::NodeOptions options=rclcpp::NodeOptions());
    ~state_publisher();
};
