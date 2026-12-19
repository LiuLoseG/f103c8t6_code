#pragma once

#include "bsp_pwm.h"
#include "stm32f103xb.h"
#include <cstdint>

struct tb6612_encoder_t
{
    int32_t encoder_value{0};
    int32_t last_encoder_value{0};
    int32_t round{0};
};

struct tb6612_gpio_t
{
    GPIO_TypeDef *gpio_port{nullptr};

    uint16_t gpio_pin1{0};
    uint16_t gpio_pin2{0};
};

class tb6612_drive_class : public pwm_class
{
   public:
        void set_motor_gpio(GPIO_TypeDef *gpio_port, uint16_t gpio_pin1, uint16_t gpio_pin2);

        void drv_tb6612_init(TIM_HandleTypeDef *pwm_handle, uint32_t pwm_channel, GPIO_TypeDef *gpio_port, uint16_t gpio_pin1, uint16_t gpio_pin2);

        void motor_stop_work();

        void motor_control(float control_v);

        void motor_close_loop_control();

        void motor_get_fdb_velocity();

        float get_motor_fdb_v() const noexcept {return fdb_v_;}
        float get_motor_fdb_rpm() const noexcept {return fdb_rpm_;}
        int32_t get_motor_ref_enc() const noexcept {return encoder_.encoder_value;}

   private:
        tb6612_gpio_t gpio_{};
        tb6612_encoder_t encoder_{};

        float fdb_v_{0.0f};                    // 反馈电机转速(rad/s)
        float fdb_rpm_{0.0f};                  // 反馈电机转速(rpm)
        float ref_v_{0.0f};                    // 参考电机转速(rad/s)
        float ref_rpm_{0.0f};                  // 参考电机转速(rpm)

        bool stop_flag_{false};
}