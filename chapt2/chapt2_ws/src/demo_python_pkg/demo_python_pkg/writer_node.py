import rclpy
from demo_python_pkg.person_node import PersonNode

class WriterNode(PersonNode):
    def __init__(self,node_name:str,name:str,age:int,book:str):
        print(f"调用了WriterNode init 给函数赋了一个属性")
        super().__init__(node_name,name,age) #调用父类init
        self.book = book
    
    def read(self):
        self.get_logger().info(f"{self.name}写了一本《{self.book}》")

def main():
    rclpy.init()
    node = WriterNode('xiaoxin','高慧薪',18,'如何轻松保研985')
    node.eat('鸡蛋灌饼')
    node.read()
    rclpy.spin(node)
    rclpy.shutdown()