#include "drv_servo_motor.h"

void servo_class::set_servo_form(servo_form_e servo_form)
{
    servo_form_ = servo_form;

    switch (servo_form_)
    {
        case SERVO_90:
            angle_max_ = 90.0f;
            break;
        case SERVO_180:
            angle_max_ = 180.0f;
            break;
        case SERVO_270:
            angle_max_ = 270.0f;
            break;
        case SERVO_360:
            angle_max_ = 360.0f;
            break;
        default:
            angle_max_ = 180.0f; // 默认设置为180度
            break;
    }
}

void servo_class::set_angle(float angle)
{
    if (angle < 0.0f || angle > angle_max_)
    {
        return;
    }

    angle_ = angle;

    float duty_ratio = 0.025f + (angle / angle_max_) * 0.10f; // 假设占空比范围为5%到15%

    set_duty_ration(duty_ratio);
}

void servo_class::drv_servo_init(TIM_HandleTypeDef *pwm_handle, uint32_t pwm_channel, servo_form_e servo_form)
{
    set_tim_handle(pwm_handle);
    set_pwm_channel(pwm_channel);
    set_servo_form(servo_form);
    start_pwm();
    set_angle(0.0f); // 初始化时设置角度为0度
}