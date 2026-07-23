#ifndef _PID_CONTROLLER_H_
#define _PID_CONTROLLER_H_

class PidController
{
public:
    PidController() = default;
    PidController(float kp, float ki, float kd);

private:
    // PID 参数，可调节
    float target_;
    float out_min_;
    float out_max_;
    float kp_;
    float ki_;
    float kd_;
    // PID 中间过程值
    float error_;
    float error_sum_;
    float derror_;
    float prev_error_;
    float intergral_up_ = 2500;

public:
    float update(float current);                   // 提供当前值返回下次输出值，也就是PID值
    void update_target(float target);              // 更新目标值
    void update_pid(float kp, float ki, float kd); // 更新PID参数
    void set_out_limit(float min, float max);          // 设置PID输出限制
    void reset();                                  // 重置PID参数
};
#endif //_PID_CONTROLLER_H_