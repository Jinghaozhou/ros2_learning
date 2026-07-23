import rclpy
from rclpy.node import Node
from tf2_ros import StaticTransformBroadcaster #静态坐标发射器
from geometry_msgs.msg import TransformStamped #消息接口
from tf_transformations import quaternion_from_euler #欧拉角转四元数
import math # 角度转弧度

class StaticTFBroadcaster(Node):
    def __init__(self):
        super().__init__('static_tf_broadcaster')
        self.static_broadcaster = StaticTransformBroadcaster(self)
        self.pubish_static_tf()

    def pubish_static_tf(self):
        """发布静态坐标变换 从base link 到camera link 的坐标关系"""
        transform = TransformStamped()
        transform.header.frame_id = "base_link" #父坐标系
        transform.header.stamp = self.get_clock().now().to_msg() #时间戳
        transform.child_frame_id = "camera_link" #子坐标系      
        # 对平移部分赋值
        transform.transform.translation.x = 0.5
        transform.transform.translation.y = 0.3
        transform.transform.translation.z = 0.6
        # 欧拉角转四元数 
        q = quaternion_from_euler(math.radians(180),0,0)
        #对旋转部分赋值
        transform.transform.rotation.x = q[0]
        transform.transform.rotation.y = q[1]
        transform.transform.rotation.z = q[2]
        transform.transform.rotation.w = q[3]
        # 发布静态坐标变换
        self.static_broadcaster.sendTransform(transform)    
        self.get_logger().info("发布静态TF:{}".format(transform))

def main():
    rclpy.init()
    node = StaticTFBroadcaster()
    rclpy.spin(node)
    rclpy.shutdown()
