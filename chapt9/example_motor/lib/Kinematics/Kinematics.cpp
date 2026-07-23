#include "Arduino.h"
#include "Kinematics.h"

// 设置两个轮子之间的距离，单位mm
void Kinematics::set_wheel_distance(float wheel_distance)
{
    wheel_distance_ = wheel_distance;
}
// 设置电机每个脉冲对应的距离，单位mm
void Kinematics::set_motor_param(uint8_t motor_id, float per_pulse_distance)
{
    motor_params_[motor_id].per_pulse_distance = per_pulse_distance;
}
// 运动学正解算，输入两个轮子的实时速度，输出当前机器人实时的角速度和线速度
void Kinematics::kinematics_forward(float left_speed, float right_speed,
                                    float *out_linear_speed, float *out_angular_speed)
{
    *out_linear_speed = (left_speed + right_speed) / 2.0;
    *out_angular_speed = (right_speed - left_speed) / wheel_distance_;
}
// 运动学逆解算，输入当前目标的角速度和线速度，输出两个轮子实时的目标速度
void Kinematics::kinematics_inverse(float linear_speed, float angular_speed,
                                    float *out_left_speed, float *out_right_speed)
{
    *out_left_speed = linear_speed - angular_speed * wheel_distance_ / 2.0;
    *out_right_speed = linear_speed + angular_speed * wheel_distance_ / 2.0;
}
// 输入左右轮编码器数据和当前时间，更新电机速度
void Kinematics::update_motor_speed(uint64_t current_time, int32_t left_tick, int32_t right_tick)
{
    int16_t delta_ticks[2] = {0, 0};               // 编码器计数值的变化量
    int16_t dt = current_time - last_update_time_; // 计算时间间隔 ms

    // 计算电机速度，单位mm/s
    delta_ticks[0] = left_tick - motor_params_[0].last_encoder_ticks;
    delta_ticks[1] = right_tick - motor_params_[1].last_encoder_ticks;
    motor_params_[0].motor_speed = delta_ticks[0] * motor_params_[0].per_pulse_distance / dt * 1000;
    motor_params_[1].motor_speed = delta_ticks[1] * motor_params_[1].per_pulse_distance / dt * 1000;
    update_odom(dt); // 更新里程计

    // 为了下次计算速度，保存当前的编码器计数值和时间戳
    motor_params_[0].last_encoder_ticks = left_tick;
    motor_params_[1].last_encoder_ticks = right_tick;
    last_update_time_ = current_time;
}
// 获取电机速度
float Kinematics::get_motor_speed(uint8_t motor_id)
{
    if (motor_id < 0 || motor_id > 1)
    {
        return -1;
    }
    return motor_params_[motor_id].motor_speed;
}

odom_t &Kinematics::get_odom()
{
    return odom_;
}
void Kinematics::TransAngleInPI(float angle, float *out_angle)
{
    *out_angle = angle;
    while (*out_angle > PI)
    {
        *out_angle -= 2 * PI;
    }
    while (*out_angle < -PI)
    {
        *out_angle += 2 * PI;
    }
}
void Kinematics::update_odom(uint16_t dt)
{
    float dt_s = dt / 1000.0; // 将毫秒转换为秒
    // 用左右轮实时速度进行运动学正解，更新实时的线速度和角速度
    kinematics_forward(motor_params_[0].motor_speed, motor_params_[1].motor_speed,
                             &odom_.linear_speed, &odom_.angular_speed);
    // 计算里程计信息
    odom_.linear_speed = odom_.linear_speed / 1000.0; // 把单位从毫米换算成米
    // 角度积分
    odom_.angle += odom_.angular_speed * dt_s;
    TransAngleInPI(odom_.angle, &odom_.angle);
    // 计算机器人沿着前进方向行走距离
    float delta_distance = odom_.linear_speed * dt_s;
    // 把位移分解到X轴和Y轴
    odom_.x += delta_distance * std::cos(odom_.angle);
    odom_.y += delta_distance * std::sin(odom_.angle);
}