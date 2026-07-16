import os, xacro

from launch import LaunchDescription
from launch.substitutions import FileContent, PathJoinSubstitution, LaunchConfiguration, Command
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription, SetEnvironmentVariable

from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.parameter_descriptions import ParameterValue

from ros_gz_sim.actions import GzServer

from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    slange_pkg_path = get_package_share_directory("slange")
    urdf_path = os.path.join(slange_pkg_path, 'urdf', 'snake.urdf')
    config_path = os.path.join(slange_pkg_path, 'config', 'snake.yaml')
    gazeboconfig_path = os.path.join(slange_pkg_path, 'urdf', 'gazeboros2_config.urdf')
    rviz_config_path =  os.path.join(slange_pkg_path, 'rviz', 'urdf.rviz')

    use_sim_time = LaunchConfiguration('use_sim_time', default='false')
    ros_gz_sim_pkg_path = get_package_share_directory("ros_gz_sim")
    gz_launch_path = PathJoinSubstitution([ros_gz_sim_pkg_path, 'launch', 'gz_sim.launch.py'])

    snake_len = 10
    createSnakeURDF(urdf_path, snake_len)
    createSnakeconfig(config_path, snake_len)
    creategazeboros2Config(gazeboconfig_path, snake_len)

    os.environ['GZ_SIM_RESOURCE_PATH'] = os.path.join(slange_pkg_path, 'urdf')
    os.environ['GZ_SIM_PLUGIN_PATH'] = os.path.join(slange_pkg_path, 'plugins')

    return LaunchDescription([
        DeclareLaunchArgument(
            'use_sim_time',
            default_value='true',
            description='Use simulation (Gazebo) clock if true'
        ),
    
        IncludeLaunchDescription(
            PythonLaunchDescriptionSource(gz_launch_path),
            launch_arguments={
                'gz_args': [PathJoinSubstitution([slange_pkg_path, 'worlds/example_world.sdf']), ' -r'],
                'on_exit_shutdown': 'true'
            }.items(),
        ),
        
        # Åpner et rviz vindu
        Node(
            package='rviz2',
            executable='rviz2',
            arguments=['-d', rviz_config_path],
            output='screen'
        ),

        Node(
            package='robot_state_publisher',
            executable='robot_state_publisher',
            name='robot_state_publisher',
            output='screen',
            parameters=[{
                'use_sim_time': use_sim_time,
                'robot_description': ParameterValue(
                    Command(['xacro ', urdf_path]), value_type=str
                )
            }],
        ),

        Node(
            package='ros_gz_sim',
            executable='create',
            arguments=[
                '-topic', 'robot_description',
                '-name', 'snake',
                '-z', '0.5'
            ],
            output='screen'
        ),

        Node(
            package='controller_manager', 
            executable='spawner', 
            arguments=['joint_state_broadcaster']
        ),

        Node(
            package='controller_manager', 
            executable='spawner', 
            arguments=['forward_position_controller']
        ),

        Node(
            package='slange',
            executable='state_publisher',
            name='State_publisher',
            arguments=["snake_len", str(snake_len)]
        ),

        Node(
            package="ros_gz_bridge",
            executable="parameter_bridge",
            arguments=['/clock@rosgraph_msgs/msg/Clock[gz.msgs.Clock'],
            parameters=[{
                "qos_overrides./tf_static.publisher.durability": "transient_local"
            }],
            output="screen",
        ),
    ])


def createSnakeURDF(urdf_path, snake_len):
    string = '''<?xml version="1.0"?>
<robot xmlns:xacro="http://www.ros.org/wiki/xacro" name="slangerobot">

    <xacro:include filename="$(find slange)/urdf/ledd.urdf"/>
    <xacro:include filename="$(find slange)/urdf/gazeboros2_config.urdf"/>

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


def createSnakeconfig(config_path, snake_len):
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

def creategazeboros2Config(path, snake_len):
    config_path = os.path.join(get_package_share_directory("slange"))

    string = f'''<?xml version="1.0"?>
<robot xmlns:xacro="http://www.ros.org/wiki/xacro" name="ledd">
<ros2_control name="slangerobot" type="system">   
    <hardware>
        <plugin>gz_ros2_control/GazeboSimSystem</plugin>
        <param name="position_proportional_gain">3000</param>
    </hardware>'''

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