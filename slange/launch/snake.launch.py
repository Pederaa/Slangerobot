import os, xacro

from launch import LaunchDescription
from launch.substitutions import PathJoinSubstitution
from launch.actions import DeclareLaunchArgument

from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare

from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    ld = LaunchDescription()

    slange_pkg_path = get_package_share_directory("slange")
    urdf_path = os.path.join(slange_pkg_path, 'urdf', 'ledd.urdf')
    rviz_config_path =  os.path.join(slange_pkg_path, 'rviz', 'urdf.rviz')

    # Legger til rviz konfigurasjonen
    rviz_arg = DeclareLaunchArgument(name="rvizconfig", default_value=rviz_config_path, description="Absoulute path to the rviz config file")
    ld.add_action(rviz_arg)

    robot_desc = xacro.process_file(urdf_path).toxml()

    return LaunchDescription([
        Node(
            package='rviz2',
            executable='rviz2',
            arguments=['-d', rviz_config_path],
            output='screen'
        ),

        Node(
            package='slange',
            executable='minimal_publisher',
            name='Drunken_sailor'
        ),

        Node(
            package='slange',
            executable='minimal_subscriber',
            name='Spymaster'
        )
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