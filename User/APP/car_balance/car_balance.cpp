#include "car_balance.h"
#include "cmsis_os2.h"
#include "main.h"
#include "wit_gyro.h"
#include "drv_a4950_drive_new.h"
#include "lqr.h"

#define CHASSIS_RADIUS 0.0325f //它表示车体（轮）半径，单位为 米（0.0325 m≈32.5 mm）

a4950_drive_class left_motor;
a4950_drive_class right_motor;

// float matrix[12] = 
// {
//   -18.8982,  -62.8421, -192.3529,  -62.4388,    8.4515,    8.4519,
//   -18.8982,  -62.8421, -192.3529,  -62.4388,   -8.4515,   -8.4519
// };

// lqr car_lqr;

// float car_speed = 0.0f; //小车速度，单位为m/s，根据实际需求调整
// float car_distance = 0.0f; //小车行驶距离，单位为m，根据实际需求调整

/**
 * @brief 初始化小车平衡控制相关的外设和参数
 * @param None
 */
void car_balance_init()
{
    left_motor.init(&htim2, &htim1, TIM_CHANNEL_2, TIM_CHANNEL_4);
    right_motor.init(&htim2, &htim3, TIM_CHANNEL_1, TIM_CHANNEL_3);
    // // 电机初始化
    // right_motor.init(&htim2, &htim3, TIM_CHANNEL_1, TIM_CHANNEL_3);
    // left_motor.init(&htim2, &htim1, TIM_CHANNEL_2, TIM_CHANNEL_4);

    // // LQR控制器参数初始化
    // lqr_set_matrix_K(&car_lqr, matrix);
    // car_lqr.output_max = 1000.0f; // 设置输出最大值，根据实际需求调整
}

/**
 * @brief 获取电机反馈速度
 * @param None
 */
void car_motor_fdb_velocity_get()
{
    // right_motor.motor_get_fdb_velocity();
    // left_motor.motor_get_fdb_velocity();

    // car_speed = (-right_motor.get_motor_fdb_v() + left_motor.get_motor_fdb_v()) / 2.0f * CHASSIS_RADIUS; // 计算小车速度，单位为m/s，根据实际需求调整
    // car_distance += car_speed * 0.005f; // 根据采样周期计算行驶距离，单位为m

}

/**
 * @brief 小车平衡控制
 * @param None
 */
void car_balance_control()
{
    // // 这里可以添加平衡控制算法，例如LQR控制器
    // right_motor.motor_control_rpm(0);
    // left_motor.motor_control_rpm(0);
    // car_motor_fdb_velocity_get();
    // car_lqr.state_feedback[0] = car_distance; // 位置状态
    // car_lqr.state_feedback[1] = car_speed; // 速度状态
    // car_lqr.state_feedback[2] = wit_data.get_pitch(); // 角度状态
    // car_lqr.state_feedback[3] = wit_data.get_gyroy(); // 角速度状态

    // car_lqr.state_feedback[4] = wit_data.get_yaw(); // 侧倾角状态
    // car_lqr.state_feedback[5] = wit_data.get_gyroz(); // 侧倾角速度状态

    // car_lqr.state_ref[0] = 0.0f; // 位置参考值
    // car_lqr.state_ref[1] = 0.0f; // 速度参考值，可以根据实际需求调整
    // car_lqr.state_ref[2] = 0.0f; // 角度参考值
    // car_lqr.state_ref[3] = 0.0f; // 角速度参考值
    // car_lqr.state_ref[4] = 0.0f; // 侧倾角参考值
    // car_lqr.state_ref[5] = 0.0f; // 侧倾角速度参考值

    // lqr_calc(&car_lqr);

    // float ccr_l,ccr_r;
    // ccr_l = car_lqr.output[0] / car_lqr.output_max * 180.0f; // 获取LQR控制器输出
    // ccr_r = car_lqr.output[1] / car_lqr.output_max * 180.0f; // 获取LQR控制器输出
    
    // right_motor.motor_control_rpm(-ccr_l);
    // left_motor.motor_control_rpm(-ccr_l);

}

/**
 * @brief 启动平衡任务
 * @param argument 任务参数
 */
extern "C" void start_balance_task(void *argument)
{
    car_balance_init();
    osDelay(100); // 等待系统稳定

    for(;;)
    {
        // car_motor_fdb_velocity_get();
        // car_balance_control();
        left_motor.data_process();
        right_motor.data_process();

        right_motor.set_target_current(20);
        right_motor.control_calculate_callback();
        
        left_motor.set_target_current(20);
        left_motor.control_calculate_callback();
        osDelay(5);
    }
    
}

/**
 * @brief 左侧编码器轮数计数
 * @param None
 */
extern "C" void car_balance_encoder_round_count_left(void)
{
    // left_motor.encoder_round_count();
    left_motor.tim_encoder_round_count();
}

/**
 * @brief 右侧编码器轮数计数
 * @param None
 */
extern "C" void car_balance_encoder_round_count_right(void)
{
    // right_motor.encoder_round_count();
    right_motor.tim_encoder_round_count();
}


