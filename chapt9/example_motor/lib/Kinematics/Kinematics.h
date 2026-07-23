#ifndef _KINEMATICS_H_
#define _KINEMATICS_H_

#include "Arduino.h"

typedef struct
{
    float per_pulse_distance;   // 每个脉冲对应的距离，单位mm
    float motor_speed;          // 电机的速度,单位mm/s
    int64_t last_encoder_ticks; // 上一次读取的编码器计数值
} motor_param_t;

typedef struct
{
    float x;             // m
    float y;             // m
    float angle;         // rads
    float linear_speed;  // m/s
    float angular_speed; // rads/s
} odom_t;                // 定义里程计结构体
/**
 * 1.运动学正逆解算（两个轮子的实时速度->当前机器人实时的角速度和线速度
 * /当前目标的角速度和线速度->两个轮子实时的目标速度
 *
 */
class Kinematics
{
public:
    Kinematics() = default;

private:
    /*data*/
    motor_param_t motor_params_[2]; // 电机参数数组，存储两个电机的参数
    odom_t odom_;                   // 用于存储里程计信息
    uint64_t last_update_time_ = 0; // 上一次更新电机速度的时间戳，单位毫秒
    float wheel_distance_;          // 两个轮子之间的距离，单位mm

public:
    // 更新里程计数据
    odom_t &get_odom();
    void update_odom(uint16_t dt);
    void TransAngleInPI(float angle, float *out_angle);
    // 设置两个轮子之间的距离，单位mm
    void set_wheel_distance(float wheel_distance);
    // 设置电机参数
    void set_motor_param(uint8_t motor_id, float per_pulse_distance);
    // 运动学正解算，输入两个轮子的实时速度，输出当前机器人实时的角速度和线速度
    void kinematics_forward(float left_speed, float right_speed,
                            float *out_linear_speed, float *out_angular_speed);
    // 运动学逆解算，输入当前目标的角速度和线速度，输出两个轮子实时的目标速度
    void kinematics_inverse(float linear_speed, float angular_speed,
                            float *out_left_speed, float *out_right_speed);
    // 更新电机速度和编码器数据
    void update_motor_speed(uint64_t current_time, int32_t left_tick, int32_t right_tick);
    // 获取电机速度
    float get_motor_speed(uint8_t motor_id);
};

#endif //_KINEMATICS_H_