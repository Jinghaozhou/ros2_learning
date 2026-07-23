#include <Arduino.h>
#include <Esp32McpwmMotor.h>
#include <Esp32PcntEncoder.h>
#include <PidController.h>
#include <Kinematics.h>

// 引入Micro Ros 和 wifi相关的库
#include <WiFi.h>
#include <micro_ros_platformio.h>
#include <rcl/rcl.h>
#include <rclc/rclc.h>
#include <rclc/executor.h>
#include <geometry_msgs/msg/twist.h>              //运动指令消息接口
#include <nav_msgs/msg/odometry.h>                //里程计消息接口
#include <micro_ros_utilities/string_utilities.h> //引入字符串内存分配初始化工具

rcl_subscription_t sub_cmd_vel;        // 创建运动指令订阅者
geometry_msgs__msg__Twist msg_cmd_vel; // 订阅的数据存到这里

rcl_publisher_t pub_odom;         // 创建一个里程计发布者
nav_msgs__msg__Odometry msg_odom; // 里程计数据存在这里
rcl_timer_t timer;                // 定时器可以定时调用某个函数

// 声明一些相关的结构体对象
rcl_allocator_t allocator; // 内存分配器，用来动态内存分配管理
rclc_support_t support;    // 用于存储时钟
rclc_executor_t executor;  // 执行器
rcl_node_t node;           // 节点

Esp32McpwmMotor motor;           // 创建电机对象
Esp32PcntEncoder encoders[2];    // 创建一个编码器对象数组用于存储两个编码器
PidController pid_controller[2]; // 创建一个PID控制器数组用于存储两个PID控制器
Kinematics kinematics;           // 创建运动学对象

float target_linear_speed = 200; // 目标线速度，单位mm/s
float target_angular_speed = 2;  // 目标角速度，单位rad/s
float out_left_speed = 0;        // 左轮目标速度，单位mm/s
float out_right_speed = 0;       // 右轮目标速度，单位mm/s
void timer_callback(rcl_timer_t *timer, int64_t last_call_time)
{
    //包装里程计
    odom_t odom = kinematics.get_odom();                                        // 获取当前里程计
    int64_t stamp = rmw_uros_epoch_millis();                                    // 获取与当前的时间
    msg_odom.header.stamp.sec = static_cast<int32_t>(stamp / 1000);             // 秒部分
    msg_odom.header.stamp.nanosec = static_cast<int32_t>((stamp % 1000) * 1e6); // 纳秒部分
    msg_odom.pose.pose.position.x = odom.x;
    msg_odom.pose.pose.position.y = odom.y;
    msg_odom.pose.pose.orientation.w = cos(odom.angle * 0.5);
    msg_odom.pose.pose.orientation.x = 0;
    msg_odom.pose.pose.orientation.y = 0;
    msg_odom.pose.pose.orientation.z = sin(odom.angle * 0.5);
    msg_odom.twist.twist.linear.x = odom.linear_speed;
    msg_odom.twist.twist.angular.z = odom.angular_speed;
    //发布里程计
    if(rcl_publish(&pub_odom,&msg_odom,NULL)!=RCL_RET_OK)
    {   Serial.printf("error: odom pub failed"); }
}
void twist_callback(const void *msg_in)
{
    // 将收到的消息指针转化成 geomotry_msg_twist 类型的指针
    const geometry_msgs__msg__Twist *msg = (const geometry_msgs__msg__Twist *)msg_in;
    // 提取目标线速度和角速度
    target_linear_speed = msg->linear.x * 1000;
    target_angular_speed = msg->angular.z;
    // 运动学逆解算
    kinematics.kinematics_inverse(target_linear_speed, target_angular_speed, &out_left_speed, &out_right_speed);
    Serial.printf("OUT:left_speed:%.2f mm/s, right_speed:%.2f mm/s\n", out_left_speed, out_right_speed);
    pid_controller[0].update_target(out_left_speed);
    pid_controller[1].update_target(out_right_speed);
}

void microros_task(void *args)
{
    // 1. 设置传输协议并延迟一段时间等待设置的完成
    IPAddress agent_ip;
    agent_ip.fromString("192.168.199.27");                               // 设置agent的代理位置
    set_microros_wifi_transports("ZTE-MAX", "66666666", agent_ip, 8888); // 设置传输协议
    delay(2000);                                                         // 延迟2秒等待连接wifi
    // 2. 初始化内存分配器
    allocator = rcl_get_default_allocator(); // 获取默认的内存分配器
    // 3. 初始化支持
    rclc_support_init(&support, 0, NULL, &allocator); // 初始化支持
    // 4. 初始化节点
    rclc_node_init_default(&node, "fishbot_motion_control", "", &support); // 初始化节点
    // 5. 初始化执行器
    unsigned int num_handles = 2;                                             // 订阅和计时器的数量
    rclc_executor_init(&executor, &support.context, num_handles, &allocator); // 初始化执行器
    // 6.初始化订阅者并将其添加到执行器中
    rclc_subscription_init_best_effort(&sub_cmd_vel, &node, ROSIDL_GET_MSG_TYPE_SUPPORT(geometry_msgs, msg, Twist), "/cmd_vel");
    rclc_executor_add_subscription(&executor, &sub_cmd_vel, &msg_cmd_vel, &twist_callback, ON_NEW_DATA);
    // 初始化 msg
    msg_odom.header.frame_id = micro_ros_string_utilities_set(msg_odom.header.frame_id, "odom");
    msg_odom.child_frame_id = micro_ros_string_utilities_set(msg_odom.child_frame_id, "base_footprint");
    // 初始化发布者和定时器
    rclc_publisher_init_best_effort(&pub_odom, &node, ROSIDL_GET_MSG_TYPE_SUPPORT(nav_msgs, msg, Odometry), "/odom");
    rclc_timer_init_default(&timer, &support, RCL_MS_TO_NS(50), timer_callback);
    rclc_executor_add_timer(&executor, &timer);
    // 时间同步
    while (!rmw_uros_epoch_synchronized())
    {
        rmw_uros_sync_session(1000);
        delay(10);
    }
    // 7. 循环执行器
    rclc_executor_spin(&executor);
}

// setup 函数
void setup()
{
    // 初始化串口
    Serial.begin(115200); // 设置串口波特率为115200
    // 设置电机
    motor.attachMotor(0, 22, 23); // 设置电机0的PWM引脚为22和23
    motor.attachMotor(1, 12, 13); // 设置电机1的PWM引脚为12和13
    // 设置编码器
    encoders[0].init(0, 32, 33); // 初始化第一个编码器，使用GPIO 32和33连接
    encoders[1].init(1, 26, 25); // 初始化第二个编码器，使用GPIO 26和25连接\   
    // 设置PID参数
    pid_controller[0].update_pid(0.625, 0.125, 0);
    pid_controller[1].update_pid(0.625, 0.125, 0);
    pid_controller[0].set_out_limit(-100, 100);
    pid_controller[1].set_out_limit(-100, 100);
    // 设置运动学参数
    kinematics.set_wheel_distance(175);      // 设置两个轮子之间的距离为175mm
    kinematics.set_motor_param(0, 0.102925); // 设置电机0的每个脉冲对应的距离为0.102925mm
    kinematics.set_motor_param(1, 0.102925); // 设置电机1的每个脉冲对应的距离为0.102925mm
    Serial.printf("初始化完成 \n");
    // 创建任务 运行micro-R
    xTaskCreate(microros_task, "microros_task", 10240, NULL, 1, NULL);
}

void loop()
{
    delay(10);                                                                               // 等待10毫秒
    kinematics.update_motor_speed(millis(), encoders[0].getTicks(), encoders[1].getTicks()); // 更新电机速度，编码器数据和里程计数据
    motor.updateMotorSpeed(0, pid_controller[0].update(kinematics.get_motor_speed(0)));      // 更新电机0的速度
    motor.updateMotorSpeed(1, pid_controller[1].update(kinematics.get_motor_speed(1)));      // 更新电机1的速度

    // Serial.printf(
    //     "\nlinear=%.3f m/s | angular=%.3f rad/s  |"
    //     "x=%.3f  |y=%.3f  | yaw=%.3f             ",
    //     kinematics.get_odom().linear_speed,
    //     kinematics.get_odom().angular_speed,
    //     kinematics.get_odom().x,
    //     kinematics.get_odom().y,
    //     kinematics.get_odom().angle);
}
