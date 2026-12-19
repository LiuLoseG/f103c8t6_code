#include "drv_a4950_drive.h"

/**
 * @brief 初始化A4950驱动
 * @param pwm_handle PWM定时器句柄
 * @param encoder_handle 编码器定时器句柄
 * @param pwm_channel1 PWM通道1
 * @param pwm_channel2 PWM通道2
 */
void a4950_drive_class::drv_a4950_init(TIM_HandleTypeDef *pwm_handle, TIM_HandleTypeDef *encoder_handle, uint32_t pwm_channel1, uint32_t pwm_channel2)
{

    // 设置绑定的定时器PWM参数
    set_tim_handle(0, pwm_handle);
    set_tim_handle(1, encoder_handle);

    set_pwm_channel(0, pwm_channel1);
    set_pwm_channel(1, pwm_channel2);

    start_tim_encoder(encoder_handle); // 启动编码器接口
    
    start_pwm(0); // 启动PWM输出
    start_pwm(1); // 启动PWM输出
    set_duty_ration(0, 0.0f);
    set_duty_ration(1, 0.0f);

    motor_stop_work(); // 初始化时停止电机
}

/**
 * @brief 停止电机工作
 */
void a4950_drive_class::motor_stop_work()
{
    set_stop_flag(true);

    ref_v_ = 0.0f;
    ref_rpm_ = 0.0f;

    set_duty_ration(0, 0.0f);
    set_duty_ration(1, 0.0f);
}

/**
 * @brief 电机控制函数，输入为期望的转速（单位：rpm）
 * @param control_v 期望转速（rpm）
 */
void a4950_drive_class::motor_control_rpm(float control_v)
{
    static float duty_ratio = 0.0f;

    ref_rpm_ = control_v;
    ref_v_ = ref_rpm_ * RPM2RADS;

    if (stop_flag_ == true)
    {
        motor_stop_work();
        return;
    }
        // 将控制量转换为PWM占空比，并设置PWM输出
       duty_ratio = control_v / A4950_MOTOR_MAX_RPM; // 电机的额定转速RPM对应100%占空比 
    if (control_v >= 0.0f)
    {
        set_duty_ration(0, 1.0f); // 正转
        set_duty_ration(1, 1.0f - duty_ratio);
    }

    else
    {
        set_duty_ration(0, 1.0f + duty_ratio); // 反转
        set_duty_ration(1, 1.0f);
    }
}

/**
 * @brief 电机闭环控制函数，输入为期望的转速（单位：rpm）
 * @param control_v 期望转速（rpm）
 */
void a4950_drive_class::motor_close_loop_control_rpm(float control_v)
{
    if (stop_flag_ == true)
    {
        motor_stop_work();
        return;
    }

    // 进行PID控制来闭电机的速度环

    motor_control_rpm(control_v);
}

/**
 * @brief 电机控制函数，输入为期望的转速（单位：rad/s）
 * @param control_v 期望转速（rad/s）
 */
void a4950_drive_class::motor_control_v(float control_v)
{
    float control_rpm = control_v / RPM2RADS;
    motor_control_rpm(control_rpm);
}

/**
 * @brief 电机闭环控制函数，输入为期望的转速（单位：rad/s）
 * @param control_v 期望转速（rad/s）
 */
void a4950_drive_class::motor_close_loop_control_v(float control_v)
{
    float control_rpm = control_v / RPM2RADS;
    motor_close_loop_control_rpm(control_rpm);
}

/**
 * @brief 获取电机反馈速度
 */
void a4950_drive_class::motor_get_fdb_velocity()
{
    // 获取编码器反馈的速度信息，并更新fdb_v_和fdb_rpm_变量

    // 上次的编码器值
    encoder_.last_encoder_value = encoder_.encoder_value;
    // 获取当前的编码器值
    // 这里需要根据具体的编码器接口来获取当前的编码器值
    encoder_.encoder_value = __HAL_TIM_GET_COUNTER(get_tim_handle(1)) + encoder_.round * A4950_MOTOR_ENCODER_PPR;

    // 获取电机转速（单位：rpm/min）
    fdb_rpm_ = A4950_SPEED_FILTER * ((float)(encoder_.encoder_value - encoder_.last_encoder_value)) 
                * (1000.0f / A4950_ENCODER_MEASURE_INTERVAL_MS) * 60.0f / (A4950_SOFT_RATIO * A4950_ENCODER_PPR * A4950_REDUCTION_RATIO) 
                + (1.0f - A4950_SPEED_FILTER) * fdb_rpm_;

    // 将转速转换为rad/s
    fdb_v_ = fdb_rpm_ * RPM2RADS;
}

/**
 * @brief 编码器轮数统计
 */
void a4950_drive_class::encoder_round_count()
{
    // 编码器轮数统计
    if (__HAL_TIM_IS_TIM_COUNTING_DOWN(get_tim_handle(1)))
    {
        encoder_.round--;
    }

    else 
    {
        encoder_.round++;
    }
}
