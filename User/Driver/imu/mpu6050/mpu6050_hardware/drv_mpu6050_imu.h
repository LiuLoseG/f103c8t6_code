#pragma once

#include "bsp_software_i2c.h"
#include "MahonyAHRS.h"
#include "mpu6050reg.h"
#include "stdint.h"
#include <cstdint>

typedef struct {
    float accel[3];
    float gyro[3];
    float euler[3];
    float euler_deg[3];
    int round;
    float yaw;
} imu_data;

typedef struct {
    //硬件i2c I2C_HandleTypeDef *hi2c;    //I2C句柄
    uint16_t addr;
    float accelbias[3];
} mpu6050_config;

typedef struct {
    uint8_t init_error;
    uint8_t bias_init_success;
    
    imu_data data;
    float temp;
    float gyrobias[3];
    
    uint16_t read_addr;
    uint16_t write_addr;
    
    mpu6050_config config;
    MahonyAHRS mahony_solver;
} mpu6050_imu;

void mpu6050_create(mpu6050_imu * obj , mpu6050_config* config);
uint8_t mpu6050_init(mpu6050_imu* obj);
void mpu6050_update(mpu6050_imu* obj);
