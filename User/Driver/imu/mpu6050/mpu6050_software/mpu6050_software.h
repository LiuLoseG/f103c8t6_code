#pragma once

#include "MahonyAHRS.h"

#include "bsp_dwt.h"

#define PI 3.1415926
#define DEG2RAD 0.0174532922
#define RAD2DEG 57.295780490442965
//量程/65536*pi/180
#define MPU6050_GYRO_SEN0  0.00013315805450396191
#define MPU6050_GYRO_SEN1  0.00026631610900792382
#define MPU6050_GYRO_SEN2  0.00053263221801584765
#define MPU6050_GYRO_SEN3  0.00106526443603169530
//量程/65536/9.8
#define MPU6050_ACCEL_SEN0 0.00059814453125
#define MPU6050_ACCEL_SEN1 0.0011962890625
#define MPU6050_ACCEL_SEN2 0.002392578125
#define MPU6050_ACCEL_SEN3 0.00478515625

#define MPU6050_BIAS_INIT_DISCARD 1000
#define MPU6050_BIAS_INIT_COUNT 2000

typedef struct {
    float gyro[3];  //陀螺仪数据，单位：弧度/秒
    float accel[3]; //加速度计数据，单位：g
    float euler[3]; //欧拉角数据，单位：弧度
    float euler_deg[3]; //欧拉角数据，单位：度
    float yaw;      //绝对航向角，单位：弧度
    int round;      //航向角转过的圈数，用于计算绝对航向角
} mpu6050_data;

typedef struct {
    uint16_t addr;      // MPU6050的I2C地址
    float accelbias[3]; //加速度计静态误差偏置，单位：g
} mpu6050_config;

typedef struct {
    uint8_t init_error; //初始化错误标志
    uint8_t bias_init_success; //偏置初始化成功标志
    
    mpu6050_data data; //传感器数据
    float temp;        //温度数据，单位：摄氏度
    float gyrobias[3]; //陀螺仪静态误差偏置，单位：弧度/秒

    mpu6050_config config; //MPU6050配置参数

    uint16_t read_addr;  //I2C读取地址
    uint16_t write_addr; //I2C写入地址

    MahonyAHRS mahony_solver; //Mahony算法解算器
    
} mpu6050_imu;

void mpu6050_create(mpu6050_imu * obj , mpu6050_config* config);
void mpu6050_update(mpu6050_imu* obj);

