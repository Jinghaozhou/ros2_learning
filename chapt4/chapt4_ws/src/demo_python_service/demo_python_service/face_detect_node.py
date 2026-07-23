import rclpy
from rclpy.node import Node
from chapt4_interfaces.srv import FaceDetector
import face_recognition
import cv2
from ament_index_python.packages import get_package_share_directory
import os
from cv_bridge import CvBridge
import time
from rcl_interfaces.msg import SetParametersResult

class FaceDetectNode(Node):
    def __init__(self):
        super().__init__('face_detect_node')
        self.default_image_path = os.path.join(get_package_share_directory('demo_python_service'), "resource/me.jpg")
        self.bridege = CvBridge()
        self.get_logger().info("人脸检测服务已启动")
        self.declare_parameter("number_of_times_to_upsample",1)
        self.declare_parameter("model","hog")
        self.number_of_times_to_upsample = self.get_parameter("number_of_times_to_upsample").value
        self.model = self.get_parameter("model").value
        self.service_=self.create_service(FaceDetector, 'face_detect', self.detect_face_callback)
        self.add_on_set_parameters_callback(self.parameter_callback)

    def parameter_callback(self,parameters):
        for parameter in parameters:
            self.get_logger().info(f"{parameter.name}->{parameter.value}")
            if parameter.name == "number_of_times_to_upsample":
                self.number_of_times_to_upsample = parameter.value
            if parameter.name == "model":
                self.model = parameter.value
        return SetParametersResult(successful=True)

    def detect_face_callback(self,request,response):
        # # 获取图片的真实路径 /home/pc/ros2_learning/chapt4/chapt4_ws/install/demo_python_service/share
        

        if request.image.data:
            cv_image = self.bridege.imgmsg_to_cv2(request.image)
        else:
            cv_image = cv2.imread(self.default_image_path)
            self.get_logger().warn("没有接收到图像，使用默认图像进行识别")
        # image 已经是cv格式了

        start_time = time.time()
        self.get_logger().info("加载完成，图像开始识别!")

        # 使用face_recognition 检测人脸
        face_locations = face_recognition.face_locations(cv_image,
        number_of_times_to_upsample=self.number_of_times_to_upsample,model=self.model)

       
        response.use_time = time.time() - start_time
        response.number = len(face_locations) #人脸数量
        for top,right,bottom,left in face_locations:
            response.top.append(top)
            response.right.append(right)
            response.bottom.append(bottom)
            response.left.append(left)
        
        self.get_logger().info('图像识别完成，检测到{}张人脸!'.format(response.number))
        return response

def main():
    rclpy.init()
    node = FaceDetectNode()
    rclpy.spin(node)
    rclpy.shutdown()