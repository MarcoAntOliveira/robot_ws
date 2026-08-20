import os
from launch import LaunchDescription
from launch_ros.actions import Node 

from launch_ros.substitutions import FindPackageShare

def generate_launch_description():
    pub_cmd=Node (
        package="manual_controller",
        executable= "nao_controller",
        output = "screen"
    )
    joy_cmd=Node (
        package="joy",
        executable= "joy_node",
        output = "screen"
    )

    # Caminho equivalente a <let name="gazebo_config_path" ... />
    gazebo_config_path = os.path.join(
        FindPackageShare('robot_bringup').find('robot_bringup'),
        'config',
        'nao_bridge.yaml',
    )

    # Equivalente ao nó <node pkg="ros_gz_bridge" ... />
    ros_gz_bridge_node = Node(
        package='ros_gz_bridge',
        executable='parameter_bridge',
        parameters=[{'config_file': gazebo_config_path}],
        output='screen',
    )

    ld = LaunchDescription()
    ld.add_action(pub_cmd)
    ld.add_action(joy_cmd)
    ld.add_action(ros_gz_bridge_node)

    return ld
