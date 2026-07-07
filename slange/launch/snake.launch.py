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
    ld = LaunchDescription()

    slange_pkg_path = get_package_share_directory("slange")
    urdf_path = os.path.join(slange_pkg_path, 'urdf', 'snake.urdf')
    rviz_config_path =  os.path.join(slange_pkg_path, 'rviz', 'urdf.rviz')
    wordls_path = os.path.join(slange_pkg_path, 'worlds')
    gz_launch_path = os.path.join(slange_pkg_path, 'launch', 'snake.launch.py')


    # Legger til rviz konfigurasjonen
    rviz_arg = DeclareLaunchArgument(name="rvizconfig", default_value=rviz_config_path, description="Absoulute path to the rviz config file")
    ld.add_action(rviz_arg)

    robot_contents = FileContent(PathJoinSubstitution([slange_pkg_path, 'urdf', 'snake.urdf']))
    robot_desc = xacro.process_file(urdf_path).toxml()
    use_sim_time = LaunchConfiguration('use_sim_time', default='false')

    return LaunchDescription([
        # IncludeLaunchDescription(
        #     PythonLaunchDescriptionSource(gz_launch_path),
        #     launch_arguments={
        #         'gz_args': os.path.join(slange_pkg_path, 'worlds/example_world.sdf'),  # Replace with your own world file
        #         'on_exit_shutdown': 'True'
        #     }.items(),
        # ),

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
            name='State_publisher'
        )

        # Starter minimal publisher-noden
        # Node(
        #     package='slange',
        #     executable='minimal_publisher',
        #     name='Drunken_sailor'
        # ),

        # # Starter minial subscriber noden
        # Node(
        #     package='slange',
        #     executable='minimal_subscriber',
        #     name='Spymaster'
        # ),

    ])

    # return launch.LaunchDescription([
    #     launch_ros.actions.Node(
    #         package='slange',
    #         executable='minimal_publisher',
    #         name='Drunken_sailor'),

    #     launch_ros.actions.Node(
    #         package='slange',
    #         executable='minimal_subscriber',
    #         name='Spymaster'),
    # ])