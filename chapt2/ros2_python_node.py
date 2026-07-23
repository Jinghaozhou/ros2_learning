import rclpy
from rclpy.node import Node

def main():
    rclpy.init() # 准备初始化工作：分配资源、设置环境变量等
    node =Node('python_node') #创建一个叫做Python_node 的节点实例 
    node.get_logger().info('你好 python 节点！') #使用节点的日志记录器输出一条信息 
    node.get_logger().warn('警告一下') #使用节点的日志记录器输出一条信息 
    rclpy.spin(node)#运行这个节点，这个节点不会退出，除非被主动退出
    rclpy.shutdown()#关闭ROS2客户端库


if __name__ == '__main__':
    main()

# export RCUTILS_CONSOLE_OUTPUT_FORMAT=[{function_name}:{line_number}]:{message}
# [main:7]:你好 python 节点！
# [main:8]:警告一下
