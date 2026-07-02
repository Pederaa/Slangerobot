from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    ld = LaunchDescription()

    ld.add_action(Node(
        package='slange',
        executable='minimal_publisher',
        name='Drunken_sailor'),
    )

    ld.add_action(Node(
        package='slange',
        executable='minimal_subscriber',
        name='Spymaster'),
    )

    return ld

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