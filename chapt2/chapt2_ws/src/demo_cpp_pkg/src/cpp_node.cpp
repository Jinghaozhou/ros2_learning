#include "iostream"
#include "rclcpp/rclcpp.hpp"

int main(int argc,char** argv)
{
    rclcpp::init(argc,argv);//把参数传递给init函数,初始化
    auto node = std::make_shared<rclcpp::Node>("cpp_node"); //使用智能指针创建一个节点对象
    RCLCPP_INFO(node->get_logger(),"你好c++节点");
    rclcpp::spin(node);//启动节点，保持节点一直运行。循环检测是否有消息需要处理
    rclcpp::shutdown();//关闭节点，释放资源
    return 0;
}