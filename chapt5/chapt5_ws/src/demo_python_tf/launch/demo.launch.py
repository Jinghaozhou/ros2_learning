import launch
import launch_ros

def generate_launch_description():
    
    #产生launch 描述
    action_node_base2cam = launch_ros.actions.Node(
        package="demo_python_tf",
        executable = "static_tf_broadcaster",
        output="log"
    )
    action_node_cam2bottle = launch_ros.actions.Node(
        package="demo_python_tf",
        executable = "dynamic_tf_broadcaster",
        output="log"
    )
    action_node_tf_listener = launch_ros.actions.Node(
        package="demo_python_tf",
        executable = "tf_listener",
        output="log"
    )
    return launch.LaunchDescription([
        #action 动作
        action_node_base2cam,
        action_node_cam2bottle,
        action_node_tf_listener
    ])
