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
    snake_urdf_path = os.path.join(slange_pkg_path, 'urdf', 'build', 'snake.urdf')

    vizualizer_pkg = get_package_share_directory('slange_viz')

    use_sim_time = LaunchConfiguration('use_sim_time', default='false')
    ros_gz_sim_pkg_path = get_package_share_directory("ros_gz_sim")
    gz_launch_path = PathJoinSubstitution([ros_gz_sim_pkg_path, 'launch', 'gz_sim.launch.py'])
    
    viz = IncludeLaunchDescription(PythonLaunchDescriptionSource(
        os.path.join(get_package_share_directory('slange_viz'),
        'launch', 
        'vis.launch.py')
        )
    )
    
    # Make urdf-file of snake given the length of the snake
    config_path = os.path.join(slange_pkg_path, 'config', 'snake.yaml')
    # gazeboconfig_path = os.path.join(slange_pkg_path, 'urdf', 'gazeboros2_config.urdf')
    rviz_config_path =  os.path.join(slange_pkg_path, 'rviz', 'urdf.rviz')
    plugin_path =  os.path.join(slange_pkg_path, 'urdf', 'build', 'gazebo_plugin.urdf')
    
    snake_len = 20
    create_main_snake(
        snake_urdf_path=snake_urdf_path,
        plugin_path=plugin_path,
        snake_len=snake_len
        )

    bridge_params = os.path.join(
        slange_pkg_path,
        'parameters',
        'bridge_parameters.yaml'
    )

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
        # Node(
        #     package='rviz2',
        #     executable='rviz2',
        #     arguments=['-d', rviz_config_path],
        #     output='screen'
        # ),

        viz,

        Node(
            package='robot_state_publisher',
            executable='robot_state_publisher',
            name='robot_state_publisher',
            output='screen',
            parameters=[{
                'use_sim_time': use_sim_time,
                'robot_description': ParameterValue(
                    Command(['xacro ', snake_urdf_path]), value_type=str
                )
            }],
        ),

        Node(
            package='ros_gz_sim',
            executable='create',
            arguments=[
                '-topic', 'robot_description',
                '-name', 'slangerobot',
                '-z', '1.0'
            ],
            output='screen',
            parameters=[{'use_sim_time': use_sim_time}]
        ),

        # Node(
        #     package='slange',
        #     executable='state_publisher',
        #     name='State_publisher',
        #     arguments=["snake_len", str(snake_len)]
        # ),

        Node(
            package='slange',
            executable='joint_reference_generator',
            name='joint_reference_generator',
            arguments=["snake_len", str(snake_len)],
            parameters=[{'use_sim_time': use_sim_time}]
        ),

        Node(
            package='slange',
            executable='shape_curve_manager',
            name='shape_curve_manager',
            arguments=["snake_len", str(snake_len)],
            parameters=[{'use_sim_time': use_sim_time}]
        ),

        Node(
            package="ros_gz_bridge",
            executable="parameter_bridge",
            arguments=['--ros-args',
                       '-p',
                       f'config_file:={bridge_params}'],
            output="screen",
            parameters=[{'use_sim_time': use_sim_time}]
        )
    ])