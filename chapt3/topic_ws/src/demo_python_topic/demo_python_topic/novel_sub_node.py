import espeakng
import rclpy
import time
from rclpy.node import Node
from example_interfaces.msg import String
from queue import  Queue
import threading

class NovelSubnode(Node):
    def __init__(self,node_name):
        super().__init__(node_name)
        self.get_logger().info(f'{node_name},启动！')
        self.novels_queue_ = Queue()
        self.novel_subscriber_= self.create_subscription(String,'novel',self.novel_callback,10)
        self.speech_thread_ = threading.Thread(target = self.speak_thread)
        self.speech_thread_.start()
    
    def novel_callback(self,msg):
        # 当收到话题的时候就会触发callback 函数，把话题里面的消息存到队列里
        self.novels_queue_.put(msg.data)

    def speak_thread(self):
        speaker = espeakng.Speaker()
        speaker.voice = 'zh'

        while rclpy.ok():#检测ros 上下文是否ok
            if self.novels_queue_.qsize()>0:
                text = self.novels_queue_.get()
                self.get_logger().info(f'{text}')
                speaker.say(text)#说
                speaker.wait()#等他说完
            else:
                #让当前线程休眠
                time.sleep(1)
def main():
    rclpy.init()
    node = NovelSubnode('xiaoxin_novel_read')
    rclpy.spin(node)
    rclpy.shutdown()