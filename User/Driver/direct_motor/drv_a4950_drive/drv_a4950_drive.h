#pragma once

#include "bsp_pwm.h"
#include "stm32f103xb.h"
#include <cstdint>

#define A4950_MOTOR_ENCODER_PPR 65536

#define A4950_MOTOR_MAX_RPM 250.0f // 电机空载最大速度，单位：rpm

#define A4950_SPEED_FILTER 0.95f    // 速度一阶低通滤波系数

#define A4950_ENCODER_MEASURE_INTERVAL_MS 5.0f   // 编码器测量间隔，单位毫秒
#define A4950_ENCODER_PPR 11 // 编码器每转脉冲数（Pulse Per Revolution）
#define A4950_SOFT_RATIO 4 // 译码倍频系数（常见为AB相四倍频）
#define A4950_REDUCTION_RATIO 30 // 电机减速比 减速比（电机轴转速 / 输出轴转速）

#define RPM2RADS 0.10471975f // 转速单位转换：RPM转为rad/s的换算系数（2 * π / 60）


struct a4950_encoder_t
{
    int32_t encoder_value{0};
    int32_t last_encoder_value{0};
    int32_t round{0};
};

class a4950_drive_class : public pwm_class
{
   public:
        // 构造函数
        a4950_drive_class() = default;

        // 设置电机停止标志
        void set_stop_flag(bool stop_flag) { stop_flag_ = stop_flag; }

        // 初始化函数，绑定定时器和PWM通道
        void drv_a4950_init(TIM_HandleTypeDef *pwm_handle, TIM_HandleTypeDef *encoder_handle, uint32_t pwm_channel1, uint32_t pwm_channel2);

        // 关闭电机工作函数
        void motor_stop_work();

        // 电机控制函数，输入为期望的转速（单位：rpm）
        void motor_control_rpm(float control_v);

        // 电机闭环控制函数，输入为期望的转速（单位：rpm）
        void motor_close_loop_control_rpm(float control_v);

        // 电机控制函数，输入为期望的转速（单位：rad/s）
        void motor_control_v(float control_v);

        // 电机闭环控制函数，输入为期望的转速（单位：rad/s）
        void motor_close_loop_control_v(float control_v);

        // 获取电机反馈速度函数，更新fdb_v_和fdb_rpm_变量
        void motor_get_fdb_velocity();

        // 编码器轮数统计函数
        void encoder_round_count();
        
        // 获取电机反馈速度和转速的接口函数
        float get_motor_fdb_v() const noexcept {return fdb_v_;}
        float get_motor_fdb_rpm() const noexcept {return fdb_rpm_;}
        int32_t get_motor_ref_enc() const noexcept {return encoder_.encoder_value;}

   private:
        a4950_encoder_t encoder_{};

        float fdb_v_{0.0f};                    // 反馈电机转速(rad/s)
        float fdb_rpm_{0.0f};                  // 反馈电机转速(rpm)
        float ref_v_{0.0f};                    // 参考电机转速(rad/s)
        float ref_rpm_{0.0f};                  // 参考电机转速(rpm)

        bool stop_flag_{false};
};