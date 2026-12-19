#pragma once

#include "main.h"

/**
 * @brief 初始化DWT,传入参数为CPU频率,单位MHz
 *
 * @param CPU_Freq_mHz CPU频率,单位MHz
 */
void bsp_dwt_init(uint32_t cpu_freq_mhz);



/**
 * @brief DWT延时函数,单位为微秒/us
 * @attention 该函数不受中断是否开启的影响,可以在临界区和关闭中断时使用
 * @note 禁止在__disable_irq()和__enable_irq()之间使用HAL_Delay()函数,应使用本函数
 *
 * @param Delay 延时时间,单位为微秒/us
 */
void bsp_dwt_delay_us(uint32_t delay_us);



/**
 * @brief DWT延时函数,单位为毫秒/ms
 * @attention 该函数不受中断是否开启的影响,可以在临界区和关闭中断时使用
 * @note 禁止在__disable_irq()和__enable_irq()之间使用HAL_Delay()函数,应使用本函数
 *
 * @param Delay 延时时间,单位为毫秒/ms
 */
void bsp_dwt_delay_ms(float delay_ms);

