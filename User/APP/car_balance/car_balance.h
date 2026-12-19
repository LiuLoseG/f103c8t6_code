#pragma once

#include "bsp_uart.h"
#include "lqr.h"
#include "main.h"
#ifdef __cplusplus
#include "wit_gyro.h"
#include "drv_a4950_drive_new.h"

extern a4950_drive_class left_motor;
extern a4950_drive_class right_motor;
#endif

#ifdef __cplusplus
extern "C" {
#endif

void car_balance_encoder_round_count_left(void);
void car_balance_encoder_round_count_right(void);

#ifdef __cplusplus
}
#endif
