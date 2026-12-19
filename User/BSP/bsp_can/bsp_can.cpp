/**
 * @file bsp_can.cpp
 * @brief STM32F103 经典CAN通信BSP, 由FDCAN版本移植适配
 */

#include "bsp_can.h"

volatile CAN_RxFrame_TypeDef can1_rxframe;

// CAN通信发送缓冲区
uint8_t can1_0x1fe_tx_data[8];
uint8_t can1_0x1ff_tx_data[8];
uint8_t can1_0x200_tx_data[8];
uint8_t can1_0x2fe_tx_data[8];
uint8_t can1_0x2ff_tx_data[8];

// 接收错误的ISR安全计数器, 主循环可读取并处理
volatile uint32_t can_rx_error_count = 0;

/**
 * @brief 配置过滤器、启动CAN并开启中断
 *
 * @param hcan CAN句柄
 * @return bool 配置是否成功
 */
static bool bsp_can_start(CAN_HandleTypeDef *hcan)
{
    CAN_FilterTypeDef filter = {0};

    // 掩码全0, 接收所有标准ID报文
    filter.FilterIdHigh = 0x0000;
    filter.FilterIdLow = 0x0000;
    filter.FilterMaskIdHigh = 0x0000;
    filter.FilterMaskIdLow = 0x0000;
    filter.FilterFIFOAssignment = CAN_FILTER_FIFO0;
    filter.FilterBank = 0;
    filter.FilterMode = CAN_FILTERMODE_IDMASK;
    filter.FilterScale = CAN_FILTERSCALE_32BIT;
    filter.FilterActivation = CAN_FILTER_ENABLE;
    filter.SlaveStartFilterBank = 14;

    if (HAL_CAN_ConfigFilter(hcan, &filter) != HAL_OK)
    {
        return false;
    }

    // 已在监听状态时无需重复启动, 保证初始化可重入
    if (hcan->State == HAL_CAN_STATE_READY)
    {
        if (HAL_CAN_Start(hcan) != HAL_OK)
        {
            return false;
        }
    }

    if (HAL_CAN_ActivateNotification(hcan,
                                     CAN_IT_RX_FIFO0_MSG_PENDING |
                                     CAN_IT_ERROR_WARNING |
                                     CAN_IT_ERROR_PASSIVE |
                                     CAN_IT_BUSOFF |
                                     CAN_IT_ERROR) != HAL_OK)
    {
        return false;
    }

    return true;
}

/**
 * @brief CAN初始化函数
 *
 * @param hcan 指向CAN句柄的指针
 */
void bsp_can_init(CAN_HandleTypeDef *hcan)
{
    if (hcan == nullptr)
    {
        return;
    }

    if (hcan->Instance == CAN1)
    {
        can1_rxframe.hcan = hcan;
    }

    if (!bsp_can_start(hcan))
    {
        Error_Handler();
    }
}

/**
 * @brief CAN发送函数
 *
 * @param hcan CAN句柄
 * @param id 标准ID, 范围0~0x7FF
 * @param data 指向发送数据的指针
 * @param len 发送数据的长度, 范围0~8
 * @retval uint8_t CAN_SUCCESS: 发送成功, CAN_LINE_BUSY: 总线忙或参数错误
 */
uint8_t bsp_can_send(CAN_HandleTypeDef *hcan, uint16_t id, uint8_t *data, uint32_t len)
{
    // 检测传入can句柄是否有效
    if (hcan == nullptr)
    {
        return CAN_LINE_BUSY;
    }

    // 经典CAN不支持的长度
    if (len > 8)
    {
        return CAN_LINE_BUSY;
    }

    // 无有效载荷时允许数据指针为空
    if (len > 0 && data == nullptr)
    {
        return CAN_LINE_BUSY;
    }

    CAN_TxHeaderTypeDef tx_header;
    tx_header.StdId = id & 0x7FFU;
    tx_header.ExtId = 0U;
    tx_header.IDE = CAN_ID_STD;
    tx_header.RTR = CAN_RTR_DATA;
    tx_header.DLC = len;
    tx_header.TransmitGlobalTime = DISABLE;

    // 非阻塞发送: 若发送邮箱已满, 立即返回, 避免阻塞破坏控制周期
    if (HAL_CAN_GetTxMailboxesFreeLevel(hcan) == 0U)
    {
        return CAN_LINE_BUSY;
    }

    uint32_t tx_mailbox;
    if (HAL_CAN_AddTxMessage(hcan, &tx_header, data, &tx_mailbox) != HAL_OK)
    {
        return CAN_LINE_BUSY;
    }

    return CAN_SUCCESS;
}

/**
 * @brief 一拖四CAN发送函数, 适用于一拖四电机的CAN发送
 *
 * @param hcan 绑定的CAN总线
 * @param can_tx_id 绑定的CAN ID
 * @param tx_data 发送数据缓冲区
 * @param frequency 发送频率, 相较于任务频率的分频发送
 */
void bsp_can_1_to_4_transmit(CAN_HandleTypeDef *hcan, uint16_t can_tx_id, uint8_t *tx_data, Can_transmit_frequency_t frequency)
{
    // 每个调用点只绑定一个频率，使用静态 tick 实现分频
    static uint16_t tick = 0;

    // 1000Hz: 每次调用都发送
    if (frequency == Can_transmit_frequency_1000Hz)
    {
        bsp_can_send(hcan, can_tx_id, tx_data, 8);
        return;
    }

    tick++;

    // 500Hz: 每2次调用发送1次（tick 为偶数时发送）
    if (frequency == Can_transmit_frequency_500Hz && (tick % 2 == 0))
    {
        bsp_can_send(hcan, can_tx_id, tx_data, 8);
        return;
    }

    // 250Hz: 每4次调用发送1次（tick 为4的倍数时发送）
    else if (frequency == Can_transmit_frequency_250Hz && (tick % 4 == 0))
    {
        bsp_can_send(hcan, can_tx_id, tx_data, 8);
        return;
    }
}

/**
 * @brief CAN1接收回调函数弱定义
 *
 * @param rx_frame 指向接收到的CAN帧的指针
 */
__weak void can1_rx_callback(const volatile CAN_RxFrame_TypeDef *rx_frame)
{
    (void)rx_frame;
}

/**
 * @brief CAN接收FIFO0消息挂起中断回调函数
 *
 * @param hcan CAN句柄
 */
extern "C" void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    if (hcan == nullptr || hcan->Instance != CAN1)
    {
        return;
    }

    // 一次中断可能有多帧待处理, 循环读取直至FIFO0为空
    while (HAL_CAN_GetRxFifoFillLevel(hcan, CAN_RX_FIFO0) > 0U)
    {
        CAN_RxHeaderTypeDef header;
        uint8_t data[8];

        if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &header, data) != HAL_OK)
        {
            can_rx_error_count++;
            break;
        }

        // 逐字段写入volatile接收帧, 避免直接结构体赋值
        can1_rxframe.hcan = hcan;
        can1_rxframe.header.StdId = header.StdId;
        can1_rxframe.header.ExtId = header.ExtId;
        can1_rxframe.header.IDE = header.IDE;
        can1_rxframe.header.RTR = header.RTR;
        can1_rxframe.header.DLC = header.DLC;
        can1_rxframe.header.Timestamp = header.Timestamp;
        can1_rxframe.header.FilterMatchIndex = header.FilterMatchIndex;
        can1_rxframe.rx_len = (uint8_t)header.DLC;

        for (uint8_t i = 0; i < 8U; i++)
        {
            can1_rxframe.data[i] = (i < header.DLC) ? data[i] : 0U;
        }

        can1_rxframe.rx_time_stamp = HAL_GetTick();

        can1_rx_callback(&can1_rxframe);
    }
}

/**
 * @brief CAN错误中断回调函数
 *
 * @param hcan CAN句柄
 */
extern "C" void HAL_CAN_ErrorCallback(CAN_HandleTypeDef *hcan)
{
    if (hcan == nullptr)
    {
        return;
    }

    // 总线关闭后重新初始化并重启CAN以恢复收发
    if ((hcan->ErrorCode & HAL_CAN_ERROR_BOF) != 0U)
    {
        hcan->ErrorCode = HAL_CAN_ERROR_NONE;
        if (HAL_CAN_Init(hcan) == HAL_OK)
        {
            (void)bsp_can_start(hcan);
        }
    }
}
