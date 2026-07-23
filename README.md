# ROS2 学习项目

基于鱼香ROS的《**ROS 2 机器人开发：从入门到实践**》一书的配套练习代码。

## 📖 学习资源

- **书籍**：《ROS 2 机器人开发：从入门到实践》（Hands-on ROS 2 for Robotics Programming: From Introduction to Practice）
  - 作者：桑欣（网名"小鱼"，鱼香ROS社区创始人）
  - 出版社：机械工业出版社，2024年7月
  - ISBN：9787111758068
- **在线教程**：[动手学ROS2（Humble版）](https://github.com/fishros/d2l-ros2)
- **教程官网**：[fishros.org.cn](https://fishros.org.cn)
- **作者公众号**：鱼香ROS

## 📂 目录结构

| 章节 | 目录 | 内容 |
|------|------|------|
| 第2章 | `chapt2/` | ROS2 基础入门：C++/Python 节点编写、CMake 配置 |
| 第3章 | `chapt3/` | 话题通信：发布者/订阅者、自定义消息接口 |
| 第4章 | `chapt4/` | 服务通信：客户端/服务端编程 |
| 第5章 | `chapt5/` | 动作通信 & TF2 坐标变换 |
| 第6章 | `chapt6/` | Gazebo 仿真 & URDF 机器人建模 |
| 第7章 | `chapt7/` | Navigation2 自主导航 |
| 第8章 | `chapt8/` | Pluginlib 插件机制 |
| 第9章 | `chapt9/` | 真机实战：FishBot 机器人、micro-ROS、ESP32 固件 |

第9章的 `chapt9/` 目录包含：
- `fishbot_ws/` — FishBot 机器人 ROS2 工作空间
- `example_led/` — ESP32 LED 控制示例
- `example_motor/` — ESP32 电机控制示例
- `example_imu/` — ESP32 IMU 传感器示例
- `example_ultrasound/` — ESP32 超声波传感器示例
- `example_project/` — ESP32 综合项目

## 🙏 第三方开源组件

本项目使用了以下开源组件，感谢原作者的贡献：

| 组件 | 来源 | 许可证 |
|------|------|--------|
| [YDLIDAR ROS2 Driver](https://github.com/YDLIDAR/ydlidar_ros2) | Shenzhen Yuedeng Technology | Apache 2.0 |
| [micro-ROS-Agent](https://github.com/micro-ROS/micro-ROS-Agent) | micro-ROS 官方 | Apache 2.0 |
| [micro_ros_msgs](https://github.com/micro-ROS/micro_ros_msgs) | micro-ROS 官方 | Apache 2.0 |
| [ros_serial2wifi](https://gitee.com/fishros/ros_serial2wifi) | 鱼香ROS | — |
| [micro_ros_platformio](https://github.com/micro-ROS/micro_ros_platformio) | micro-ROS 官方 | Apache 2.0 |
| [MPU6050_light](https://github.com/jrowberg/i2cdevlib) | Jeff Rowberg | MIT |

## 🛠️ 开发环境

- **ROS2 版本**：Humble
- **系统**：Ubuntu 22.04
- **单片机平台**：ESP32（PlatformIO）
- **机器人平台**：FishBot

## ⚠️ 声明

本项目为个人学习记录，代码主要来源于：
1. 《ROS 2 机器人开发：从入门到实践》书籍示例
2. [鱼香ROS/动手学ROS2](https://github.com/fishros/d2l-ros2) 开源课程
3. [fishros/fishbot](https://github.com/fishros/fishbot) 开源项目

版权归原作者所有。如有问题请联系删除。
