#include <rclcpp/rclcpp.hpp>
#include <custom_rosmessages/msg/scp.hpp>
#include <custom_rosmessages/msg/scp_list.hpp>

#include <shape_curve_manager.h>
#include <scp_class.h>

#include <chrono>
#include <vector>
#include <array>
#include <cmath>
#include <stdexcept>

using namespace std::chrono;

shape_curve_manager::shape_curve_manager(rclcpp::NodeOptions options) : rclcpp::Node("shape_curve_manager", options){
    shape_curve_point_pub_ = this->create_publisher<custom_rosmessages::msg::SCPList>("shape_curve_point", 10);

    s_head_pub_ = this->create_publisher<std_msgs::msg::Float32>("s_head", 10);

    timer_ = this->create_wall_timer(20ms,std::bind(&shape_curve_manager::publish,this));

    int points_in_circle = 40;
    float l = 0.16;
    float r = points_in_circle*l/(2*3.14);
    for (int i=0; i<points_in_circle; i++){
        gait_segment_circle.push_back(SCP(r*cos(2*3.14*i/points_in_circle), r*sin(2*3.14*i/points_in_circle), deg2rad(i*360/points_in_circle)));
    }

    for (int i=0; i<100; i++){
        extend_shape_curve(this->gait_segment_lateral_undulation);
    }
}

shape_curve_manager::~shape_curve_manager(){}

void shape_curve_manager::publish(){
    // Publish SCP points
    custom_rosmessages::msg::SCPList shape_curve_point_msg;
    for (size_t i=0; i<scp_to_publish.size(); i++){
        custom_rosmessages::msg::SCP p;
        p.pos.x  = scp_to_publish.at(i).get_x();
        p.pos.y  = scp_to_publish.at(i).get_y();
        p.alpha  = scp_to_publish.at(i).get_alpha();
        p.psi    = scp_to_publish.at(i).get_psi();

        shape_curve_point_msg.list.emplace_back(p);
    }

    this->shape_curve_point_pub_->publish(shape_curve_point_msg);


    // Publish s_head
    std_msgs::msg::Float32 s_head_msg;
    this->shead_current += this->vel;
    s_head_msg.data = shead_current;
    this->s_head_pub_->publish(s_head_msg);
}

void shape_curve_manager::extend_shape_curve(std::vector<SCP> gait_segment){
    // Generate SCP points

    for(auto gait_segment_point : gait_segment){
        SCP p_prev = scp_to_publish.back();

        auto [x, y] = gait_segment_point.rotate_point_aruond_psi(p_prev.get_psi());

        SCP p;
        p.set_x(p_prev.get_x() + x);
        p.set_y(p_prev.get_y() + y);
        p.set_psi(gait_segment_point.get_psi());
        p.set_alpha(gait_segment_point.get_alpha());

        this->scp_to_publish.push_back(p);
    }
}

void shape_curve_manager::flush(int s_last){
    if (s_last < 0 || s_last > this->shead_current){
        throw std::invalid_argument("invalid s_last");
    }

    this->scp_to_publish.erase(scp_to_publish.begin(), scp_to_publish.begin() + s_last);
    this->shead_current -= s_last;

    this->publish();
}

int main(int argc, char * argv[]){
    rclcpp::init(argc,argv);
    rclcpp::spin(std::make_shared<shape_curve_manager>(rclcpp::NodeOptions()));
    rclcpp::shutdown();
    return 0;
}