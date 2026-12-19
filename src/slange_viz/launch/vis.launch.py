import os

from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    rviz_config = os.path.join(
        get_package_share_directory('slange_viz'),
        'rviz',
        'snake.rviz'
    )

    return LaunchDescription([
        Node(
            package='slange_viz',
            executable='shape_curve_visualizer',
            output='screen'
        ),

        Node(
            package='rviz2',
            executable='rviz2',
            arguments=['-d', rviz_config],
            output='screen'
        ),

        # Node(
        #     package='joint_state_publisher',
        #     executable='joint_state_publisher',
        #     parameters=[{'use_sim_time': True}],
        # ),
    ])