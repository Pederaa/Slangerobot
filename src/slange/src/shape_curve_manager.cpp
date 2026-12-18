#include <rclcpp/rclcpp.hpp>
#include <custom_rosmessages/msg/scp.hpp>
#include <custom_rosmessages/msg/scp_list.hpp>

#include <shape_curve_manager.h>
#include <scp_class.h>

#include <chrono>

using namespace std::chrono;

shape_curve_manager::shape_curve_manager(rclcpp::NodeOptions options) : rclcpp::Node("shape_curve_manager", options){
    shape_curve_point_pub_ = this->create_publisher<custom_rosmessages::msg::SCPList>("shape_curve_point", 10);

    s_head_pub_ = this->create_publisher<std_msgs::msg::Float32>("s_head", 10);

    timer_ = this->create_wall_timer(33ms,std::bind(&shape_curve_manager::publish,this));
}

shape_curve_manager::~shape_curve_manager(){}

void shape_curve_manager::publish(){
    // Generate SCP points
    std::vector<SCP> global_scp = {};
    global_scp.push_back(SCP(0, 0, 0));

    for(int i=0; i<10; i++){
        SCP p0 = global_scp.back();

        SCP p;
        p.set_x(1 + p0.get_x());
        p.set_y(p0.get_y());
        p.set_psi(p0.get_psi());


        global_scp.push_back(p);
    }

    // Publish SCP points
    custom_rosmessages::msg::SCPList shape_curve_point_msg;
    for (size_t i=0; i<global_scp.size(); i++){
        custom_rosmessages::msg::SCP p;
        p.pos.x  = global_scp.at(i).get_x();
        p.pos.y  = global_scp.at(i).get_y();
        p.alpha  = global_scp.at(i).get_psi();
        p.psi    = global_scp.at(i).get_psi();

        shape_curve_point_msg.list.emplace_back(p);
    }

    this->shape_curve_point_pub_->publish(shape_curve_point_msg);


    // Publish s_head
    std_msgs::msg::Float32 s_head_msg;
    this->shead_current += 33E-3*this->vel;
    s_head_msg.data = shead_current;
    this->s_head_pub_->publish(s_head_msg);
}

int main(int argc, char * argv[]){
    rclcpp::init(argc,argv);
    rclcpp::spin(std::make_shared<shape_curve_manager>(rclcpp::NodeOptions()));
    rclcpp::shutdown();
    return 0;
}