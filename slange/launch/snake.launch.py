import os, xacro

from launch import LaunchDescription
from launch.substitutions import FileContent, PathJoinSubstitution, LaunchConfiguration, Command
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription

from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.parameter_descriptions import ParameterValue

from ros_gz_sim.actions import GzServer

from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    slange_pkg_path = get_package_share_directory("slange")
    urdf_path = os.path.join(slange_pkg_path, 'urdf', 'snake.urdf')
    rviz_config_path =  os.path.join(slange_pkg_path, 'rviz', 'urdf.rviz')

    use_sim_time = LaunchConfiguration('use_sim_time', default='false')

    snake_len = 50
    createSnakeURDF(urdf_path, snake_len)

    return LaunchDescription([
        DeclareLaunchArgument(
            'use_sim_time',
            default_value='false',
            description='Use simulation (Gazebo) clock if true'),
        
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
            package='slange',
            executable='state_publisher',
            name='State_publisher',
            arguments=["snake_len", str(snake_len)]
        )
    ])


def createSnakeURDF(urdf_path, snake_len):
    string = '<?xml version="1.0"?>' + '\n'
    string += '<robot xmlns:xacro="http://www.ros.org/wiki/xacro" name="slangerobot">' + '\n'
    string += '<xacro:include filename="$(find slange)/urdf/ledd.urdf"/>' + '\n'

    for i in range(1, snake_len):
        string += f'<xacro:ledd index="{i}"/>' + '\n'
    
    string += f'<xacro:ledd index="{snake_len}" end="true"/>' + '\n'

    string += '</robot>'

    with open(urdf_path, "w") as file:
        file.write(string)