#include "wit_gyro.h"

volatile wit_gyro wit_data;	//使用volatile，防止中断中调用本结构体导致数据错乱

void wit_gyro::init(uart_manger_object *uart_manager) volatile
{
    //初始化串口管理器
    uart_manager_ = uart_manager;
}

void wit_gyro::wit_data_analysis(uint8_t *buf, uint16_t len) volatile
{
    if (buf == nullptr || len < WIT_DATA_SIZE) {
        return;
    }

    uint16_t offset = 0;
    while (offset + WIT_DATA_SIZE <= len) {
        if (buf[offset] != WIT_DATA_TYPE_PORT) {
            ++offset;
            continue;
        }

        uint8_t type = buf[offset + 1];
        if (type != WIT_DATA_TYPE_TIME && type != WIT_DATA_TYPE_ACC &&
            type != WIT_DATA_TYPE_GYRO && type != WIT_DATA_TYPE_ANGLE &&
            type != WIT_DATA_TYPE_MAG && type != WIT_DATA_TYPE_QUAT) {
            ++offset;
            continue;
        }

        const uint8_t *frame = &buf[offset];
        switch (type)
        {
            case WIT_DATA_TYPE_TIME: //时间
                time_.year = frame[2];
                time_.month = frame[3];
                time_.day = frame[4];
                time_.hour = frame[5];
                time_.minute = frame[6];
                time_.second = frame[7];
                time_.millisecond = (frame[9] << 8 | frame[8]);
                break;

            case WIT_DATA_TYPE_ACC: //加速度
                acc_.accx = (int16_t)(frame[3] << 8 | frame[2]) / 32768.0f * 16.0f * 9.8f;
                acc_.accy = (int16_t)(frame[5] << 8 | frame[4]) / 32768.0f * 16.0f * 9.8f;
                acc_.accz = (int16_t)(frame[7] << 8 | frame[6]) / 32768.0f * 16.0f * 9.8f;
                acc_.Temperature = (int16_t)(frame[9] << 8 | frame[8]) / 100.0f;
                break;

            case WIT_DATA_TYPE_GYRO: //角速度
                gyro_.gyrox = (int16_t)(frame[3] << 8 | frame[2]) / 32768.0f * 2000.0f;
                gyro_.gyroy = (int16_t)(frame[5] << 8 | frame[4]) / 32768.0f * 2000.0f;
                gyro_.gyroz = (int16_t)(frame[7] << 8 | frame[6]) / 32768.0f * 2000.0f;
                gyro_.Voltage = (int16_t)(frame[9] << 8 | frame[8]) / 100.0f;
                break;

            case WIT_DATA_TYPE_ANGLE: //欧拉角
                angel_.roll = (int16_t)(frame[3] << 8 | frame[2]) / 32768.0f * 180.0f;
                angel_.pitch = (int16_t)(frame[5] << 8 | frame[4]) / 32768.0f * 180.0f;
                angel_.yaw = (int16_t)(frame[7] << 8 | frame[6]) / 32768.0f * 180.0f;
                angel_.Version = (int16_t)(frame[9] << 8 | frame[8]);
                break;

            case WIT_DATA_TYPE_MAG: //磁力计
                mag_.magx = (int16_t)(frame[3] << 8 | frame[2]);
                mag_.magy = (int16_t)(frame[5] << 8 | frame[4]);
                mag_.magz = (int16_t)(frame[7] << 8 | frame[6]);
                mag_.Temperature = (int16_t)(frame[9] << 8 | frame[8]) / 100.0f;
                break;

            case WIT_DATA_TYPE_QUAT: //四元数
                quat_.q0 = (int16_t)(frame[3] << 8 | frame[2]) / 32768.0f;
                quat_.q1 = (int16_t)(frame[5] << 8 | frame[4]) / 32768.0f;
                quat_.q2 = (int16_t)(frame[7] << 8 | frame[6]) / 32768.0f;
                quat_.q3 = (int16_t)(frame[9] << 8 | frame[8]) / 32768.0f;
                break;

            default:
                break;
        }

        offset += WIT_DATA_SIZE;
    }
}

void wit_gyro_uart_callback(uint8_t *buf, uint16_t len)
{
    wit_data.wit_data_analysis(buf, len);
}
