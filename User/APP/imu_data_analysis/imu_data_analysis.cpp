#include "imu_data_analysis.h"
#include "cmsis_os2.h"
#include "bsp_dwt.h"
#include <cstdint>
#include "mpu6050_software.h"

#include "bsp_software_i2c.h"

mpu6050_imu imu_sensor; //全局MPU6050对象

/**
 * @brief 初始化IMU数据分析相关的外设和参数
 * @param None
 */

void imu_data_analysis_init()
{
    mpu6050_config imu_config;
    imu_config.addr = 37; // 替换为实际的MPU6050地址
    imu_config.accelbias[0] = 0; // 替换为实际的加速度偏置
    imu_config.accelbias[1] = 0; // 替换为实际的加速度偏置
    imu_config.accelbias[2] = 0; // 替换为实际的加速度偏置

    mpu6050_create(&imu_sensor, &imu_config);
}

/**
 * @brief IMU数据分析任务
 * @param argument 任务参数
 */

extern "C" void start_imu_analys_task(void *argument)
{
    // imu_data_analysis_init();
    osDelay(500); // 等待系统稳定

    for(;;)
    {

        // mpu6050_update(&imu_sensor);
        osDelay(10); // 根据实际需求调整延时
    }
}
