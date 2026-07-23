import rclpy
from rclpy.node import Node
class PersonNode(Node):
    def __init__(self,node_name:str,name:str,age:int):
        print(f"调用了PersonNode init 给函数赋了两个属性")
        super().__init__(node_name)
        self.name = name
        self.age = age
        
    def eat(self,food_name:str):
        """
        方法：吃东西
        :food_name 食物名字
        """
        #print(f"{self.name}{self.age}岁，爱吃{food_name}")
        self.get_logger().info(f"{self.name}{self.age}岁，爱吃{food_name}")



def main():
    rclpy.init()
    node = PersonNode('xiaoxin','高慧薪',18)
    node.eat('鸡蛋灌饼')
    rclpy.spin(node)
    rclpy.shutdown()