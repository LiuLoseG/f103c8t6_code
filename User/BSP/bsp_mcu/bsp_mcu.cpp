#include "bsp_mcu.h"
#include "bsp_software_i2c.h"
#include "bsp_dwt.h"
#include "bsp_uart.h"
#include "bsp_can.h"

bool init_finished = false;

/**
 * @brief MCU外设初始化函数
 * @param None
 * @retval None
 */

extern "C" void bsp_mcu_init(void)
{
    bsp_dwt_init(72); // 初始化DWT，参数为CPU频率（MHz）
    bsp_can_init(&hcan); // 初始化CAN1，配置过滤器并开启接收中断
    
    init_finished = true;
}
