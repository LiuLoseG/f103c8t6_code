#include "bsp_dwt.h"
#include <cstdint>

static uint32_t CPU_FREQ_Hz, CPU_FREQ_Hz_ms, CPU_FREQ_Hz_us;

/**
 * @brief 初始化DWT外设
 * @param CPU_FREQ_MHz CPU频率（MHz）
 */
void bsp_dwt_init(uint32_t CPU_FREQ_MHz)
{
    /* 使能DWT外设 */
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;

    /* DWT CYCCNT寄存器计数清0 */
    DWT->CYCCNT = (uint32_t)0U;

    /* 使能Cortex-M DWT CYCCNT寄存器 */
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;

    /* 根据CPU频率，计算不同单位频率参数 */
    CPU_FREQ_Hz = CPU_FREQ_MHz * 1000000;
    CPU_FREQ_Hz_ms = CPU_FREQ_Hz / 1000;
    CPU_FREQ_Hz_us = CPU_FREQ_Hz / 1000000;

}

/**
 * @brief 延时函数，以微秒为单位
 * @param delay_us 延时时间（us）
 */
void bsp_dwt_delay_us(uint32_t delay_us)
{
    uint32_t tickstart = DWT->CYCCNT;
    uint32_t wait_us = delay_us * CPU_FREQ_Hz_us;
    while ((DWT->CYCCNT - tickstart) < wait_us) {
    }
}

/**
 * @brief 延时函数，以毫秒为单位
 * @param delay_ms 延时时间（ms）
 */
void bsp_dwt_delay_ms(float delay_ms)
{
    uint32_t tickstart = DWT->CYCCNT;
    uint32_t wait_ms = (uint32_t)((float)delay_ms * CPU_FREQ_Hz_ms);
    while ((DWT->CYCCNT - tickstart) < wait_ms);
}
