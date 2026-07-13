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
    rviz_config_path =  os.path.join(slange_pkg_path, 'rviz', 'urdf.rviz')

    use_sim_time = LaunchConfiguration('use_sim_time', default='false')
    ros_gz_sim_pkg_path = get_package_share_directory("ros_gz_sim")
    gz_launch_path = PathJoinSubstitution([ros_gz_sim_pkg_path, 'launch', 'gz_sim.launch.py'])

    snake_len = 10
    createSnakeURDF(urdf_path, snake_len)

    return LaunchDescription([
        DeclareLaunchArgument(
            'use_sim_time',
            default_value='false',
            description='Use simulation (Gazebo) clock if true'),
        
        SetEnvironmentVariable(
            'GZ_SIM_RESOURCE_PATH',
            PathJoinSubstitution([slange_pkg_path, 'urdf'])
        ),

        SetEnvironmentVariable(
            'GZ_SIM_PLUGIN_PATH',
            PathJoinSubstitution([slange_pkg_path, 'plugins'])
        ),
    
        IncludeLaunchDescription(
            PythonLaunchDescriptionSource(gz_launch_path),
            launch_arguments={
                'gz_args': [PathJoinSubstitution([slange_pkg_path, 'worlds/example_world.sdf'])],
                'on_exit_shutdown': 'True'
            }.items(),
        ),
        
        # Node(
        #     package='gz',
        #     executable='sim',
        #     arguments=['--reptype', 'gz.msgs.Boolean', '--timeout', '1000', '--req', ""]
        # ),
        
        # Åpner et rviz vindu
        # Node(
        #     package='rviz2',
        #     executable='rviz2',
        #     arguments=['-d', rviz_config_path],
        #     output='screen'
        # ),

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
            package='slange',
            executable='state_publisher',
            name='State_publisher',
            arguments=["snake_len", str(snake_len)]
        ),

        Node(
            package='ros_gz_bridge',
            executable='parameter_bridge',
            arguments=['/joint_state@sensor_msgs::msg::JointState'],
            remappings=[('/joint_state',
                         '/joint_state'),],
            output = 'screen'
        ),
    ])


def createSnakeURDF(urdf_path, snake_len):
    string = '<?xml version="1.0"?>' + '\n'
    string += '<robot xmlns:xacro="http://www.ros.org/wiki/xacro" name="slangerobot">' + '\n'
    string += '<xacro:include filename="$(find slange)/urdf/ledd.urdf"/>' + '\n'
    string += '<xacro:include filename="$(find slange)/urdf/gazeboros2_config.urdf"/>' + '\n'

    string += '<link name="world_link">' + '\n'
    string += '<xacro:inertial_box mass="2" length="2" width="2" height="2"/>'
    string += '<visual>' + '\n'
    string += '<origin xyz="0.0 0.0 0.0" rpy="0.0 0.0 0.0"/>' + '\n'
    string += '<geometry>' + '\n'
    string += '<box size="0.0 0.0 0.0"/>' + '\n'
    string += '</geometry>' + '\n'
    string += '</visual>' + '\n'
    string += '<collision>' + '\n'
    string += '<geometry>' + '\n'
    string += '<box size="0.0 0.0 0.0"/>' + '\n'
    string += '</geometry>' + '\n'
    string += '</collision>' + '\n'
    string += '</link>' + '\n'

    string += '<joint name="world_to_snake" type="continuous">' + '\n'
    string += '<origin xyz="0.0 0.0 0.0" rpy="0.0 0.0 0.0"/>' + '\n'
    string += '<parent link="world_link"/>' + '\n'
    string += '<child link="link1"/>' + '\n'
    string += '<axis xyz="0.0 0.0 1.0"/>'
    string += '</joint>' + '\n'

    for i in range(1, snake_len):
        string += f'<xacro:ledd index="{i}"/>' + '\n'
    
    string += f'<xacro:ledd index="{snake_len}" end="true"/>' + '\n'
    string += f'<xacro:ledd index="{snake_len}" end="true"/>' + '\n'

    string += '</robot>'

    with open(urdf_path, "w") as file:
        file.write(string)