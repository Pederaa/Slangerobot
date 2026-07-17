import os, xacro, sys

from launch import LaunchDescription
from launch.substitutions import FileContent, PathJoinSubstitution, LaunchConfiguration, Command
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription, SetEnvironmentVariable

from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.parameter_descriptions import ParameterValue

from ros_gz_sim.actions import GzServer

from ament_index_python.packages import get_package_share_directory
sys.path.append(os.path.join(get_package_share_directory('slange'), 'launch'))
from snake_urdf import create_main_snake

def generate_launch_description():
    slange_pkg_path = get_package_share_directory("slange")
    urdf_path = os.path.join(slange_pkg_path, 'urdf', 'snake.urdf')

    use_sim_time = LaunchConfiguration('use_sim_time', default='false')
    ros_gz_sim_pkg_path = get_package_share_directory("ros_gz_sim")
    gz_launch_path = PathJoinSubstitution([ros_gz_sim_pkg_path, 'launch', 'gz_sim.launch.py'])

    # Make urdf-file of snake given the length of the snake
    config_path = os.path.join(slange_pkg_path, 'config', 'snake.yaml')
    gazeboconfig_path = os.path.join(slange_pkg_path, 'urdf', 'gazeboros2_config.urdf')
    rviz_config_path =  os.path.join(slange_pkg_path, 'rviz', 'urdf.rviz')
    
    snake_len = 10
    create_main_snake(
        urdf_path=urdf_path, 
        config_path=config_path, 
        gazeboconfig_path=gazeboconfig_path, 
        snake_len=snake_len
        )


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
            package='slange',
            executable='snake_controller',
            name='snake_controller'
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