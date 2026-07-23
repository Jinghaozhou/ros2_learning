import rclpy
from rclpy.node import Node
from chapt4_interfaces.srv import FaceDetector
import face_recognition
import cv2
from ament_index_python.packages import get_package_share_directory
import os
from cv_bridge import CvBridge
import time
from rcl_interfaces.srv import SetParameters
from rcl_interfaces.msg import Parameter,ParameterValue,ParameterType

class FaceDetectClientNode(Node):
    def __init__(self):
        super().__init__('face_detect_client_node')
        self.bridege = CvBridge()
        self.default_image_path = os.path.join(get_package_share_directory(
            'demo_python_service'), "resource/we.jpg")
        self.get_logger().info("人脸检测客户端已启动")
        self.client = self.create_client(FaceDetector, 'face_detect')
        self.image = cv2.imread(self.default_image_path)

    def call_set_parameters(self,parameters):
        """
         调用服务，修改参数值
        """
        # 1.创建客户端，等待服务上线
        update_parm_client = self.create_client(SetParameters,"/face_detect_node/set_parameters")
        while update_parm_client.wait_for_service(timeout_sec=1.0) is False:
            self.get_logger().info("等待参数更新服务端上线！")
        # 2.创建request
        request = SetParameters.Request()
        request.parameters = parameters
        # 3.调用服务器更新参数
        future = update_parm_client.call_async(request)
        rclpy.spin_until_future_complete(self,future) #等待服务端处理完成
        response = future.result()
        return response
    def update_detect_model(self,model="hog"):
        """
        根据传入的model,构建parameters,然后调用call_set_parameters更新服务器参数
        """
        # 1.构建参数对象
        param = Parameter()
        param.name = "model"
        # 2.创建param value
        param_value = ParameterValue()
        param_value.string_value = model
        param_value.type = ParameterType.PARAMETER_STRING
        param.value = param_value
        # 3.请求更新参数
        response = self.call_set_parameters(parameters=[param])
        for result in response.results:
            self.get_logger().info(f"设置参数结果:{result.successful},{result.reason}")


    def send_request(self):
        # 1.判断服务是否可用
        while self.client.wait_for_service(timeout_sec=1.0) is False:
            self.get_logger().info('等待服务端上线')
        # 2.创建request
        request = FaceDetector.Request()
        request.image = self.bridege.cv2_to_imgmsg(self.image)
        # 3.发送请求并等待处理完成
        future = self.client.call_async(request) #现在的future并没有结果，
        # #需要等待服务段处理完成才会把结果放到future中
        # while not future.done() :
        #     time.sleep(1.0) #休眠当前线程，等待服务端处理完成 ===造成当前线程无法接受来自服务器的返回值，导致死循环 
        #rclpy.spin_until_future_complete(self,future) #等待服务端处理完成
        def result_callback(result_future):
            response = result_future.result() #获取结果
            self.get_logger().info(f"接收到响应，共有{response.number}张人脸，耗时{response.use_time:.2f}s")
            self.show_response(response)

        future.add_done_callback(result_callback) #当future中有结果时，调用result_callback函数


    def show_response(self,response):
        for i in range(response.number):
            top = response.top[i]
            right = response.right[i]
            bottom = response.bottom[i]
            left = response.left[i]
            cv2.rectangle(self.image,(left,top),(right,bottom),(0,255,0),4)
        # cv2.imshow('Face Detection Result',self.image)
        # cv2.waitKey(0) #也是阻塞的，会导致spin 无法正常运行

        

def main():
    rclpy.init()
    node = FaceDetectClientNode()
    node.update_detect_model("hog")
    node.send_request()
    node.update_detect_model("cnn")
    node.send_request()
    rclpy.spin(node)
    rclpy.shutdown()