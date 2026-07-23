import rclpy
from rclpy.node import Node
from tf2_ros import TransformBroadcaster #静态坐标发射器
from geometry_msgs.msg import TransformStamped #消息接口
from tf_transformations import quaternion_from_euler #欧拉角转四元数
import math # 角度转弧度

class TFBroadcaster(Node):
    def __init__(self):
        super().__init__('tf_broadcaster')
        self.broadcaster_ =TransformBroadcaster(self)
        self.timer_= self.create_timer(0.01,self.pubish_tf)
        self.get_logger().info("发布TF:从base_link到camera_link的坐标变换")
    def pubish_tf(self):
        """发布坐标变换 从base link 到camera link 的坐标关系"""
        transform = TransformStamped()
        transform.header.frame_id = "camera_link" #父坐标系
        transform.child_frame_id = "bottle_link" #子坐标系      
        transform.header.stamp = self.get_clock().now().to_msg() #时间戳
        # 对平移部分赋值
        transform.transform.translation.x = 0.2
        transform.transform.translation.y = 0.3
        transform.transform.translation.z = 0.5
        # 欧拉角转四元数 
        q = quaternion_from_euler(0,0,0)
        #对旋转部分赋值
        transform.transform.rotation.x = q[0]
        transform.transform.rotation.y = q[1]
        transform.transform.rotation.z = q[2]
        transform.transform.rotation.w = q[3]
        # 发布静态坐标变换
        self.broadcaster_.sendTransform(transform)    
        

def main():
    rclpy.init()
    node = TFBroadcaster()
    rclpy.spin(node)
    rclpy.shutdown()
