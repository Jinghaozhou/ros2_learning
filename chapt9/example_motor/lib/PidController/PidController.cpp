#include "PidController.h"
#include "Arduino.h"

// 构造函数，传入三个PID参数
PidController::PidController(float kp, float ki, float kd)
{
    kp_ = kp;
    ki_ = ki;
    kd_ = kd;
}

float PidController::update(float current)
{
    error_ = target_ - current; // 计算误差

    error_sum_ += error_; // 计算误差积分同时限制积分上下限
    if (error_sum_ > intergral_up_)
        error_sum_ = intergral_up_;
    if (error_sum_ < -intergral_up_)
        error_sum_ = -intergral_up_;

    derror_ = prev_error_ - error_; // 计算误差微分
    prev_error_ = error_;           // 保存当前误差值用于下次计算微分

    float output = kp_ * error_ + ki_ * error_sum_ + kd_ * derror_; // 计算PID输出值
    if (output > out_max_)
        output = out_max_; // 限制PID输出上下限
    if (output < out_min_)
        output = out_min_;
    return output;
}

void PidController::update_target(float target)
{
    target_ = target;
}
void PidController::update_pid(float kp, float ki, float kd)
{
    kp_ = kp;
    ki_ = ki;
    kd_ = kd;
}
void PidController::reset() // 重置PID参数
{
    // 中间值都设为0
    error_ = 0;
    error_sum_ = 0;
    derror_ = 0;
    prev_error_ = 0;
    intergral_up_ = 2500;
    kp_ = 0;
    ki_ = 0;
    kd_ = 0;
    out_min_ = 0;
    out_max_ = 0;
}
void PidController::set_out_limit(float min, float max) // 设置PID输出限制
{
    out_min_ = min;
    out_max_ = max;
}