#include "bsp_software_i2c.h"
#include "mpu6050_reg.h"
#include "mpu6050_software.h"
#include "bsp_dwt.h"
#include "cvector.h"
#include "stdlib.h"
#include "string.h"
#include <cstdint>

#define MPU6050_ADDRESS		0xD0		//MPU6050的I2C从机地址

uint8_t mpu6050_read_reg(uint8_t reg_address);
void mpu6050_write_reg(uint8_t reg_address, uint8_t data);
void mpu6050_get_accelerometer(short* ax, short* ay, short* az);
void mpu6050_get_gyroscope(short* gx, short* gy, short* gz);
void mpu6050_get_temperature(short* temp);
void mpu6050_set_lpf(uint16_t lpf);
void mpu6050_set_sample_rate(uint16_t rate);
void mpu6050_set_gyro_fsr(uint8_t fsr);
void mpu6050_set_accel_fsr(uint8_t fsr);


uint8_t mpu6050_init(mpu6050_imu* obj) 
{
    mpu6050_write_reg(MPU6050_PWR_MGMT1_REG, 0x80);
    bsp_dwt_delay_ms(100);
    mpu6050_write_reg(MPU6050_PWR_MGMT1_REG, 0X00);
    bsp_dwt_delay_ms(50);
    mpu6050_set_gyro_fsr(3);
    mpu6050_set_accel_fsr(1);
    mpu6050_set_sample_rate(200);
    mpu6050_write_reg(MPU6050_INT_EN_REG, 0X00);     //关闭所有中断
    mpu6050_write_reg(MPU6050_USER_CTRL_REG, 0X00);  // I2C主模式关闭
    mpu6050_write_reg(MPU6050_FIFO_EN_REG, 0X00);    //关闭FIFO
    mpu6050_write_reg(MPU6050_INTBP_CFG_REG, 0X80);  // INT引脚低电平有效
    mpu6050_write_reg(MPU6050_INT_EN_REG,0x00);      //关闭中断
    mpu6050_write_reg(MPU6050_PWR_MGMT1_REG, 0X01);

    uint8_t res = mpu6050_read_reg(MPU6050_DEVICE_ID_REG);

    if (res != 0x00) 
    {
        mpu6050_write_reg(MPU6050_PWR_MGMT1_REG, 0X01);  //设置CLKSEL,PLL X轴为参考
        mpu6050_write_reg(MPU6050_PWR_MGMT2_REG, 0X00);  //加速度与陀螺仪都工作
        mpu6050_set_sample_rate(200);                        //设置采样率为100Hz
        return 0;
    } 

    else 
    {
        bsp_dwt_delay_ms(10);
        return 1;
    }
}

void mpu6050_create(mpu6050_imu* obj, mpu6050_config* config) 
{
    obj->config = *config;

    if (obj->config.addr == 0x68) 
    {
        obj->read_addr = 0xD1;
        obj->write_addr = 0xD0;
    } 

    else 
    {
        obj->read_addr = 0xD3;
        obj->write_addr = 0xD2;
    }
    obj->bias_init_success = 0;
    obj->init_error = 0;
    obj->temp = 0;

    memset(obj->gyrobias, 0, sizeof(float) * 3);
    while (mpu6050_init(obj));
    MahonyAHRS_init(&obj->mahony_solver, 2 * 1.0, 2 * 0.0000, 200.0f);
}

short raw_g[3], raw_a[3], raw_temp;
uint8_t readBuff[6];
uint8_t flag = 0;

void mpu6050_update(mpu6050_imu* obj) 
{
    mpu6050_get_gyroscope(&raw_g[0], &raw_g[1], &raw_g[2]);
    mpu6050_get_accelerometer(&raw_a[0], &raw_a[1], &raw_a[2]);
    mpu6050_get_temperature(&raw_temp);

    obj->data.gyro[0] = raw_g[0] * MPU6050_GYRO_SEN2;
    obj->data.gyro[1] = raw_g[1] * MPU6050_GYRO_SEN2;
    obj->data.gyro[2] = raw_g[2] * MPU6050_GYRO_SEN2;

    obj->data.accel[0] = raw_a[0] * MPU6050_ACCEL_SEN1;
    obj->data.accel[1] = raw_a[1] * MPU6050_ACCEL_SEN1;
    obj->data.accel[2] = raw_a[2] * MPU6050_ACCEL_SEN1;

    obj->temp = 36.25f + (float)raw_temp / 340.0f;        //根据MPU6050手册的温度计算公式计算温度值，单位：摄氏度

    if(!obj->bias_init_success) 
    {
        static uint16_t init_count = 0;
        ++init_count;
        
        if (init_count < MPU6050_BIAS_INIT_DISCARD)
        {
            return;
        }

        else if (init_count < MPU6050_BIAS_INIT_COUNT + MPU6050_BIAS_INIT_DISCARD) 
        {
            obj->gyrobias[0] += obj->data.gyro[0];
            obj->gyrobias[1] += obj->data.gyro[1];
            obj->gyrobias[2] += obj->data.gyro[2];
        } 

        else if (init_count == MPU6050_BIAS_INIT_COUNT + MPU6050_BIAS_INIT_DISCARD) 
        {
            obj->gyrobias[0] /= MPU6050_BIAS_INIT_COUNT;
            obj->gyrobias[1] /= MPU6050_BIAS_INIT_COUNT;
            obj->gyrobias[2] /= MPU6050_BIAS_INIT_COUNT;
            obj->bias_init_success = 1;
        } 

        else 
        {
            init_count = 0;
        }
        return;
    }

    //校准静态误差
    obj->data.gyro[0] -= obj->gyrobias[0];
    obj->data.gyro[1] -= obj->gyrobias[1];
    obj->data.gyro[2] -= obj->gyrobias[2];
    obj->data.accel[0] -= obj->config.accelbias[0];
    obj->data.accel[1] -= obj->config.accelbias[1];
    obj->data.accel[2] -= obj->config.accelbias[2];

    // Mahony算法姿态解算
    MahonyAHRS_update(&obj->mahony_solver, obj->data.gyro[0], obj->data.gyro[1],
                      obj->data.gyro[2], obj->data.accel[0], obj->data.accel[1],
                      obj->data.accel[2]);

    memcpy(obj->data.euler, obj->mahony_solver.euler, sizeof(float) * 3);

    obj->data.euler_deg[0] = obj->data.euler[0] * RAD2DEG;
    obj->data.euler_deg[1] = obj->data.euler[1] * RAD2DEG;
    obj->data.euler_deg[2] = obj->data.euler[2] * RAD2DEG;
    
    static float last_yaw = 0;
    if ((obj->data.euler[0] - last_yaw) > 3.141592) obj->data.round--;
    if ((obj->data.euler[0] - last_yaw) < -3.141592) obj->data.round++;
    obj->data.yaw = obj->data.euler[0] + obj->data.round * 3.1415926*2;
    last_yaw = obj->data.euler[0];
}

/**
    *@brief 获取温度值
    *@param temp - 指向温度值的指针，单位：摄氏度
    *@return 无
 */
uint8_t mpu6050_read_reg(uint8_t reg_address)
{
	uint8_t data;
	
	i2c_Start();						//I2C起始
	i2c_SendByte(MPU6050_ADDRESS);	//发送从机地址，读写位为0，表示即将写入
	i2c_WaitAck();					//接收应答
	i2c_SendByte(reg_address);			//发送寄存器地址
	i2c_WaitAck();					//接收应答
	
	i2c_Start();						//I2C重复起始
	i2c_SendByte(MPU6050_ADDRESS | 0x01);	//发送从机地址，读写位为1，表示即将读取
	i2c_WaitAck();					//接收应答
	data = i2c_ReadByte();			//接收指定寄存器的数据
	i2c_Ack();					//发送应答，给从机非应答，终止从机的数据输出
	i2c_Stop();						//I2C终止
	
	return data;
}

/**
  * @brief MPU6050写寄存器
  * @param reg_address 寄存器地址，范围：参考MPU6050手册的寄存器描述
  * @param data 要写入寄存器的数据，范围：0x00~0xFF
  * @return 无
  */
void mpu6050_write_reg(uint8_t reg_address, uint8_t data)
{
	i2c_Start();						//I2C起始
	i2c_SendByte(MPU6050_ADDRESS);	//发送从机地址，读写位为0，表示即将写入
	i2c_WaitAck();					//接收应答
	i2c_SendByte(reg_address);			//发送寄存器地址
	i2c_WaitAck();					//接收应答
	i2c_SendByte(data);				//发送要写入寄存器的数据
	i2c_WaitAck();					//接收应答
	i2c_Stop();						//I2C终止
}

/**
  * @brief 获取加速度计数据
  * @param ax, ay, az - 指向加速度计数据的指针
  * @return 无
  */
void mpu6050_get_accelerometer(short* ax, short* ay, short* az) 
{
    *ax = (mpu6050_read_reg(MPU6050_ACCEL_XOUT_H) << 8) | mpu6050_read_reg(MPU6050_ACCEL_XOUT_L);
    *ay = (mpu6050_read_reg(MPU6050_ACCEL_YOUT_H) << 8) | mpu6050_read_reg(MPU6050_ACCEL_YOUT_L);
    *az = (mpu6050_read_reg(MPU6050_ACCEL_ZOUT_H) << 8) | mpu6050_read_reg(MPU6050_ACCEL_ZOUT_L);
}

/**
  * @brief 获取陀螺仪数据
  * @param gx, gy, gz - 指向陀螺仪数据的指针
  * @return 无
  */
void mpu6050_get_gyroscope(short* gx, short* gy, short* gz) 
{
    *gx = (mpu6050_read_reg(MPU6050_GYRO_XOUT_H) << 8) | mpu6050_read_reg(MPU6050_GYRO_XOUT_L);
    *gy = (mpu6050_read_reg(MPU6050_GYRO_YOUT_H) << 8) | mpu6050_read_reg(MPU6050_GYRO_YOUT_L);
    *gz = (mpu6050_read_reg(MPU6050_GYRO_ZOUT_H) << 8) | mpu6050_read_reg(MPU6050_GYRO_ZOUT_L);
}

/**
  * @brief 获取温度值
  * @param temp - 指向温度值的指针，单位：摄氏度
  * @return 无
 */

void mpu6050_get_temperature(short* temp) 
{
    *temp = (mpu6050_read_reg(MPU6050_TEMP_OUTH_REG) << 8) | mpu6050_read_reg(MPU6050_TEMP_OUTL_REG);
}

void mpu6050_set_lpf(uint16_t lpf) 
{
    uint8_t data;
    if (lpf >= 188) {
        data = 1;
    } else if (lpf >= 98) {
        data = 2;
    } else if (lpf >= 42) {
        data = 3;
    } else if (lpf >= 20) {
        data = 4;
    } else if (lpf >= 10) {
        data = 5;
    } else {
        data = 6;
    }
    mpu6050_write_reg(MPU6050_CFG_REG, data);    //设置数字低通滤波器
}

/**
  * @brief 设置MPU6050的采样率
  * @param rate 采样率，单位：Hz，范围：4~1000
  * @return 无
 */

void mpu6050_set_sample_rate(uint16_t rate) 
{
    uint8_t data;
    if (rate > 1000) rate = 1000;
    if (rate < 4) rate = 4;
    data = 1000 / rate - 1;

    mpu6050_write_reg(MPU6050_SAMPLE_RATE_REG, data);

    //设置数字低通滤波器
    //自动设置LPF为采样率的一半
    mpu6050_set_lpf(rate / 2);
}

/**
  * @brief 设置MPU6050的陀螺仪满量程范围
  * @param fsr 0,±250dps;1,±500dps;2,±1000dps;3,±2000dps
  * @return 无
 */
void mpu6050_set_gyro_fsr(uint8_t fsr) 
{
   mpu6050_write_reg(MPU6050_GYRO_CFG_REG, fsr << 3);  //设置陀螺仪满量程范围
}

/**
  * @brief 设置MPU6050的加速度传感器满量程范围
  * @param fsr 0,±2g;1,±4g;2,±8g;3,±16g
  * @return 无
 */
void mpu6050_set_accel_fsr(uint8_t fsr)
{
    mpu6050_write_reg(MPU6050_ACCEL_CFG_REG, fsr << 3);  //设置加速度传感器满量程范围
}


    