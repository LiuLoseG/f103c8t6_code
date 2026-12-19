#pragma once

#include "stdint.h"

typedef struct
{
    float matrix_k[12];
    float state_feedback[6];
    float state_ref[6];
    float output[2];
    float output_max;
}lqr;

void lqr_set_matrix_K(lqr* obj,float* matrix_k);
void lqr_calc(lqr *obj);
