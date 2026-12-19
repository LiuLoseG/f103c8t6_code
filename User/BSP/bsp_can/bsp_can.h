#pragma once

#include "can.h"
#include "main.h"

#define CAN_SUCCESS     1
#define CAN_LINE_BUSY   0

// CAN总线发送频率枚举，适用于一拖四电机的CAN发送
typedef enum
{
    Can_transmit_frequency_1000Hz = 0,
    Can_transmit_frequency_500Hz,
    Can_transmit_frequency_250Hz,
} Can_transmit_frequency_t;

/**
 * @brief CAN接收帧结构体
 *
 */
typedef struct
{
    CAN_HandleTypeDef *hcan;
    CAN_RxHeaderTypeDef header;
    uint8_t data[8];
    uint8_t rx_len;

    // 接收时间戳
    uint64_t rx_time_stamp;
} CAN_RxFrame_TypeDef;

// STM32F103C8T6 仅有一路CAN1
extern volatile CAN_RxFrame_TypeDef can1_rxframe;

extern uint8_t can1_0x1fe_tx_data[8];    // (GM6020电流控制1-4)
extern uint8_t can1_0x1ff_tx_data[8];    // (GM6020电压控制1-4)、(GM2006电流控制5-8)、(GM3508电流控制5-8)、(DM3519电流控制5-8)
extern uint8_t can1_0x200_tx_data[8];    // (GM2006电流控制1-4)、(GM3508电流控制1-4)、(DM3519电流控制1-4)
extern uint8_t can1_0x2fe_tx_data[8];    // (GM6020电流控制5-7)
extern uint8_t can1_0x2ff_tx_data[8];    // (GM6020电压控制5-7)

extern volatile uint32_t can_rx_error_count;

void bsp_can_init(CAN_HandleTypeDef *hcan);
uint8_t bsp_can_send(CAN_HandleTypeDef *hcan, uint16_t id, uint8_t *data, uint32_t len);
void bsp_can_1_to_4_transmit(CAN_HandleTypeDef *hcan, uint16_t can_tx_id, uint8_t *tx_data, Can_transmit_frequency_t frequency);

// CAN1接收回调函数, 弱定义, 应用层重定义以进行报文分发
// 经典CAN的报文ID位于 rx_frame->header.StdId
void can1_rx_callback(const volatile CAN_RxFrame_TypeDef *rx_frame);
