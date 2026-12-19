import os
from ament_index_python.packages import get_package_share_directory

JOINT_REGULATOR_PROP_GAIN = 3000

def create_main_snake(snake_urdf_path, plugin_path, snake_len):
    create_snake_URDF(snake_urdf_path, snake_len)
    create_gazebo_plugin(plugin_path, snake_len)


def create_snake_URDF(snake_urdf_path, snake_len):
    string = '''<?xml version="1.0"?>
<robot xmlns:xacro="http://www.ros.org/wiki/xacro" name="slangerobot">

    <xacro:include filename="$(find slange)/urdf/ledd.urdf"/>
    
    <gazebo>
        <xacro:include filename="$(find slange)/urdf/build/gazebo_plugin.urdf"/>
    </gazebo>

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

    with open(snake_urdf_path, "w") as file:
        file.write(string)

def create_gazebo_plugin(plugin_path, snake_len):
    string = '''<gazebo>\t 
        <plugin filename="gz-sim-joint-trajectory-controller-system" name="gz::sim::systems::JointTrajectoryController"> \n'''

    for i in range(1, snake_len):
       string += f'     <joint_name>j{i}_to_act</joint_name>\n'    
       string += f'     <position_p_gain>500</position_p_gain>\n'
       string += "\n"


    string += f'     <topic>/model/slangerobot/joint_target_angle</topic>\n</plugin>\t '

    string += f'''
<plugin filename="gz-sim-odometry-publisher-system"
        name="gz::sim::systems::OdometryPublisher">
  <odom_frame>odom</odom_frame>
  <robot_base_frame>world_link</robot_base_frame>
  <odom_publish_frequency>50</odom_publish_frequency>
  <odom_topic>/model/slangerobot/odometry</odom_topic>
  <tf_topic>/model/slangerobot/tf_odom</tf_topic>
  <dimensions>3</dimensions>
</plugin>
'''

    string += '''
<plugin filename="gz-sim-joint-state-publisher-system"
        name="gz::sim::systems::JointStatePublisher"/>
'''

    string += '''\n</gazebo>'''

    with open(plugin_path, "w") as file:
        file.write(string)

