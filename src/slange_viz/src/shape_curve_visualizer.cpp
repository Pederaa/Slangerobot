#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float32.hpp>
#include <visualization_msgs/msg/marker.hpp>
#include <custom_rosmessages/msg/scp_list.hpp>
#include <geometry_msgs/msg/point.hpp>

#include <shape_curve_visualizer.h>

#include <cmath>

float get_w_quat_from_rad(float ang_rad){
    return cos(ang_rad/2);
}

float get_z_quat_from_rad(float ang_rad){
    return sin(ang_rad/2);
}

void shape_curve_visualizer::s_head_update(const std_msgs::msg::Float32 &msg){
    this->current_shead = msg.data;
}


void shape_curve_visualizer::points_update(const custom_rosmessages::msg::SCPList &msg){
            visualization_msgs::msg::Marker m;
            m.header.frame_id = "world_link";
            // m.header.stamp = this->now();
            m.header.stamp = rclcpp::Time(0, 0);
            m.ns = "shape_curve_centers";
            m.id = 0;
            m.type = visualization_msgs::msg::Marker::SPHERE_LIST;  // or LINE_STRIP for a curve
            // m.type = visualization_msgs::msg::Marker::ARROW;  // or LINE_STRIP for a curve
            m.action = visualization_msgs::msg::Marker::ADD;
            m.pose.orientation.w = 1.0;
            m.frame_locked = true;
            
           // Size 
            m.scale.x = m.scale.y = m.scale.z = 0.1;

            // Color
            m.color.r = 0.0; 
            m.color.g = 1.0;
            m.color.b = 1.0;

            m.color.a = 0.2;

            for (const auto &p : msg.list) {
                geometry_msgs::msg::Point g;
                g.x = p.pos.x - this->current_shead;
                // RCLCPP_INFO(this->get_logger(), "S_head: %f", this->current_shead);
                g.y = p.pos.y;
                g.z = p.pos.z;

                m.points.push_back(g);
            }

            this->marker_pub_->publish(m);




            // // ========= Draw arrows =========
            // visualization__msgs::msg::Marker arr;
            // arr.header.frame_id = "odom";
            // arr.header.stamp = this->now();
            // arr.ns = "shape_curve_directions";
            // arr.type = visualization_msgs::msg::Marker::ARROW;
            // arr.action = visualization_msgs::msg::Marker::ADD;

            // arr.scale.x = arr.scale.y = arr.scale.z = 0.1;


            // int id = 1;
            // for (const auto &p : msg.list) {
            //     arr.pose.orientation.w = get_w_quat_from_rad(p.alpha);
            //     arr.pose.orientation.z = get_z_quat_from_rad(p.alpha);
            //     arr.id = id;

            //     this->
            //     id += 1;
            // }



        }



int main(int argc, char * argv[]){
    rclcpp::init(argc,argv);
    rclcpp::spin(std::make_shared<shape_curve_visualizer>(rclcpp::NodeOptions()));
    rclcpp::shutdown();
    return 0;
}