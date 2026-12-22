#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float32_multi_array.hpp>
#include <std_msgs/msg/float32.hpp>

#include <custom_rosmessages/msg/scp.h>
#include <custom_rosmessages/msg/scp_list.h>

#include <scp_class.h>

float deg2rad(float deg){
    return deg*3.14/180;
}

class shape_curve_manager : public rclcpp::Node{
    private:
        rclcpp::Publisher<custom_rosmessages::msg::SCPList>::SharedPtr shape_curve_point_pub_;
        rclcpp::Publisher<std_msgs::msg::Float32>::SharedPtr s_head_pub_;

        rclcpp::TimerBase::SharedPtr timer_;

        float shead_current     = 0.0;
        float vel               = 0.03;      // Virtual snake propagation velocity. [m/s]
    
        SCP p_first;
        std::vector<SCP> scp_to_publish = {p_first};

        void publish();

        void extend_shape_curve(std::vector<SCP> gait_segment);
        void flush(int s_last); // Delete old shape_curve points and reset 

    public:
        shape_curve_manager(rclcpp::NodeOptions options);
        ~shape_curve_manager();

        float l = 0.16;

        // Lateral undulation movement
        std::vector<SCP> gait_segment_lateral_undulation = {
            SCP(1.5*l, 1.0*l, deg2rad(60.0)),
            SCP(1.5*l, 1.0*l, deg2rad(0.0)),
            SCP(1.5*l, -1.0*l, deg2rad(-60.0)),
            SCP(1.5*l, -1.0*l, deg2rad(0.0)),
        };
        
        
        std::vector<SCP> gait_segment_concertina = {
            SCP(l, 1.5*l, deg2rad(0.0)),
            SCP(l, -1.5*l, deg2rad(-80.0)),
            SCP(l, -1.5*l, deg2rad(0.0)),
            SCP(l, 1.5*l, deg2rad(80.0)),
            SCP(l, 1.5*l, deg2rad(0.0)),
            SCP(l, -1.5*l, deg2rad(-80.0)),

            SCP(10*l, 0, deg2rad(0.0)),
        };

        std::vector<SCP> gait_segment_sawtooth = {
            SCP(l, 0, deg2rad(0.0)),
            SCP(l, 0, deg2rad(0.0)),
            SCP(l, 0, deg2rad(0.0)),
            SCP(l, 0, deg2rad(0.0)),
            SCP(l, 0, deg2rad(0.0)),
            SCP(l, 0, deg2rad(0.0)),

            SCP(0, l, deg2rad(90.0)),
            SCP(0, l, deg2rad(90.0)),
            SCP(0, l, deg2rad(90.0)),
            SCP(0, l, deg2rad(90.0)),
            SCP(0, l, deg2rad(90.0)),
            SCP(0, l, deg2rad(90.0)),
        };

        std::vector<SCP> gait_segment_circle = {};
    };