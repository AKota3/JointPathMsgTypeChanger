from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node
from launch_ros.parameter_descriptions import ParameterValue


def generate_launch_description():
    return LaunchDescription([
        DeclareLaunchArgument(
            'input_topic',
            default_value='/display_planned_path',
            description='Input topic (moveit_msgs/msg/DisplayTrajectory)',
        ),
        DeclareLaunchArgument(
            'output_topic',
            default_value='/joint_path_pla',
            description='Output topic (trajectory_msgs/msg/JointTrajectory)',
        ),
        Node(
            package='joint_path_msg_type_changer',
            executable='display_trajectory_to_joint_trajectory_node',
            name='display_trajectory_to_joint_trajectory',
            output='screen',
            parameters=[{
                'input_topic': ParameterValue(
                    LaunchConfiguration('input_topic'), value_type=str),
                'output_topic': ParameterValue(
                    LaunchConfiguration('output_topic'), value_type=str),
            }],
        ),
    ])
