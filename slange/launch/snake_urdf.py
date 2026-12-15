import os
from ament_index_python.packages import get_package_share_directory

JOINT_REGULATOR_PROP_GAIN = 3000

def create_main_snake(urdf_path, config_path, gazeboconfig_path, plugin_path, snake_len):
    create_snake_URDF(urdf_path, snake_len)
    # create_snake_config(config_path, snake_len)
    # creategazebo_ros2_config(gazeboconfig_path, snake_len)
    create_gazebo_plugin(plugin_path, snake_len)


def create_snake_URDF(urdf_path, snake_len):
    string = '''<?xml version="1.0"?>
<robot xmlns:xacro="http://www.ros.org/wiki/xacro" name="slangerobot">

    <xacro:include filename="$(find slange)/urdf/ledd.urdf"/>
    
    <gazebo>
        <xacro:include filename="$(find slange)/urdf/gazebo_plugin.urdf"/>
    </gazebo>
    <!-- <xacro:include filename="$(find slange)/urdf/gazeboros2_config.urdf"/> -->

    <link name="world_link">
        <xacro:inertial_box mass="2" length="2" width="2" height="2"/>
        <visual>
            <origin xyz="0.0 0.0 0.0" rpy="0.0 0.0 0.0"/>
            <geometry>
                <box size="0.0 0.0 0.0"/>
            </geometry>
        </visual>
        <collision>
            <geometry>
                <box size="0.0 0.0 0.0"/>
            </geometry>
        </collision>
    </link>

    <joint name="world_to_snake" type="continuous">
        <origin xyz="0.0 0.0 0.0" rpy="0.0 0.0 0.0"/>
        <parent link="world_link"/>
        <child link="link1"/>
        <axis xyz="0.0 0.0 1.0"/>
    </joint>'''

    for i in range(1, snake_len):
        string += f'<xacro:ledd index="{i}"/>' + '\n'
    
    string += f'<xacro:ledd index="{snake_len}" end="true"/>' + '\n'
    string += '</robot>'

    with open(urdf_path, "w") as file:
        file.write(string)

def create_gazebo_plugin(plugin_path, snake_len):
    string = '''<gazebo>\t 
        <plugin filename="gz-sim-joint-trajectory-controller-system" name="gz::sim::systems::JointTrajectoryController"> \n'''

    for i in range(1, snake_len):
       string += f'     <joint_name>j{i}_to_act</joint_name>\n'    
       string += f'     <position_p_gain>500</position_p_gain>\n'
       string += "\n"

    string += '''   </plugin>\t 
    </gazebo>'''

    with open(plugin_path, "w") as file:
        file.write(string)


def create_snake_config(config_path, snake_len):
    string = '''
controller_manager:
  ros__parameters:
    update_rate: 30
    joint_state_broadcaster:
      type: joint_state_broadcaster/JointStateBroadcaster
    forward_position_controller:
      type: forward_command_controller/ForwardCommandController

forward_position_controller:
  ros__parameters:
    joints: [j1_to_act'''

    for i in range(2, snake_len):
        string += f', j{i}_to_act'
    
    string += ''']
    interface_name: position
    '''

    with open(config_path, "w") as file:
        file.write(string)


def creategazebo_ros2_config(path, snake_len):
    config_path = os.path.join(get_package_share_directory("slange"))

    string = f"""<?xml version="1.0"?>
<robot xmlns:xacro="http://www.ros.org/wiki/xacro" name="ledd">
<ros2_control name="slangerobot" type="system">   
    <hardware>
        <plugin>gz_ros2_control/GazeboSimSystem</plugin>
        <param name="position_proportional_gain">{JOINT_REGULATOR_PROP_GAIN}</param>
    </hardware>"""

    for i in range(1, snake_len):
        string += f"""<joint name="j{i}_to_act"><command_interface name="position"/><state_interface name="position"/><state_interface name="velocity"/></joint>
        """
        
    string += f"""
</ros2_control>

<gazebo>
    <plugin filename="gz_ros2_control-system" name="gz_ros2_control::GazeboSimROS2ControlPlugin">
        <parameters>{config_path}/config/snake.yaml</parameters>
    </plugin>
</gazebo>
</robot>"""

    with open(path, "w") as file:
        file.write(string)