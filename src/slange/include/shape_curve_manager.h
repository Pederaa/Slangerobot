#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float32_multi_array.hpp>
#include <std_msgs/msg/float32.hpp>

#include <custom_rosmessages/msg/scp.h>
#include <custom_rosmessages/msg/scp_list.h>

#include <scp_class.h>

class shape_curve_manager : public rclcpp::Node{
    private:
        rclcpp::Publisher<custom_rosmessages::msg::SCPList>::SharedPtr shape_curve_point_pub_;
        rclcpp::Publisher<std_msgs::msg::Float32>::SharedPtr s_head_pub_;

        rclcpp::TimerBase::SharedPtr timer_;

        float shead_current     = 0.0;
        float vel               = 0.2;      // Virtual snake propagation velocity. [m/s]
    
        SCP p_first;
        std::vector<SCP> scp_to_publish = {p_first};


    public:
        shape_curve_manager(rclcpp::NodeOptions options);
        ~shape_curve_manager();

        void extend_shape_curve(std::vector<SCP> gait_segment);
        void publish();


        // Lateral undulation movement
        std::vector<SCP> gait_segment_lateral_undulation = {
            SCP(1.5*0.1, 1.0*0.1, 1.0),
            SCP(1.5*0.1, 1.0*0.1, 0.0),
            SCP(1.5*0.1, -1.0*0.1, -1.0),
            SCP(1.5*0.1, -1.0*0.1, 0.0),
        };
        
        
        std::vector<SCP> gait_segment_concertina = {
            SCP(0.1, 1.5*0.1, 0),
            SCP(0.1, -1.5*0.1, 3.14*4/3),
            SCP(0.1, -1.5*0.1, 0),
            SCP(0.1, 1.5*0.1, -3.14*4/3),
            SCP(0.1, 1.5*0.1, 0),
            SCP(0.1, -1.5*0.1, 3.14*4/3),

            SCP(10*0.1, 0, 0),
        };

    };