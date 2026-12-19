#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float32.hpp>
#include <visualization_msgs/msg/marker.hpp>

#include <custom_rosmessages/msg/scp_list.hpp>

class shape_curve_visualizer : public rclcpp::Node{
    private:
        rclcpp::Subscription<custom_rosmessages::msg::SCPList>::SharedPtr shape_curve_point_sub_;
        rclcpp::Publisher<visualization_msgs::msg::Marker>::SharedPtr marker_pub_;


        void points_update(const custom_rosmessages::msg::SCPList &msg){
            visualization_msgs::msg::Marker m;
            m.header.frame_id = "odom";
            m.header.stamp = this->now();
            m.ns = "shape_curve";
            m.id = 0;
            m.type = visualization_msgs::msg::Marker::SPHERE_LIST;  // or LINE_STRIP for a curve
            m.action = visualization_msgs::msg::Marker::ADD;
            m.pose.orientation.w = 1.0;
            
           // Size 
            m.scale.x = m.scale.y = m.scale.z = 0.1;

            // Color
            m.color.r = 1.0; 
            m.color.g = 1.0;
            m.color.a = 0.5;

            for (const auto &p : msg.list) {
                m.points.push_back(p.pos);   // geometry_msgs/Point, no conversion needed
            }

            this->marker_pub_->publish(m);
        }


    public:
        shape_curve_visualizer(rclcpp::NodeOptions options) : rclcpp::Node("shape_curve_visualizer", options){
            shape_curve_point_sub_ = this->create_subscription<custom_rosmessages::msg::SCPList>(
                "shape_curve_point", 10,
                std::bind(&shape_curve_visualizer::points_update, this, std::placeholders::_1)
            );
            marker_pub_ = this->create_publisher<visualization_msgs::msg::Marker>("shape_curve_markers", 10);
        }

        ~shape_curve_visualizer(){};

};

int main(int argc, char * argv[]){
    rclcpp::init(argc,argv);
    rclcpp::spin(std::make_shared<shape_curve_visualizer>(rclcpp::NodeOptions()));
    rclcpp::shutdown();
    return 0;
}