import face_recognition
import cv2
from ament_index_python.packages import get_package_share_directory #获得功能包的绝对路径
import os

def main():
    # 获取图片的真实路径 /home/pc/ros2_learning/chapt4/chapt4_ws/install/demo_python_service/share
    default_image_path =os.path.join(get_package_share_directory('demo_python_service'), "resource/me.jpg")
    print(f"图片的绝对路径：{default_image_path}")
    # 使用cv2加载图片
    image =cv2.imread(default_image_path)
    # 使用face_recognition 检测人脸
    face_locations = face_recognition.face_locations(image,number_of_times_to_upsample=1,
    model = "hog")
    # 绘制人脸框
    for top,right,bottom,left in face_locations:
        cv2.rectangle(image,(left,top),(right,bottom),(255,0,0),4)
    # 显示图片
    cv2.imshow('Face Detection Results',image)
    cv2.waitKey(0)
