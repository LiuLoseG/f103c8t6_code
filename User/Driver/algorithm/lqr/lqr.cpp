#include "math.h"
#include "lqr.h"

void lqr_set_matrix_K(lqr* obj,float* matrix_k)
{
    for(uint8_t i = 0;i<12;i++)
    {
        obj->matrix_k[i] = matrix_k[i];
    }
}

void lqr_calc(lqr*obj)
{
    for(uint8_t i =0;i<2;i++)
    {
        obj->output[i] = 0;
    }
    for (uint8_t i = 0; i <2; i++)
    {
        for (int j = 0; j <6; j++)
        {
            obj->output[i] += (-obj->matrix_k[i * 6 + j]) * (obj->state_feedback[j] - obj->state_ref[j]);
        }
    }
    for(uint8_t i = 0;i<2;i++)
    {
        if(fabsf(obj->output[i])>obj->output_max)
        {
            obj->output[i] = obj->output_max * obj->output[i] / fabsf(obj->output[i]);
        }
    }
}
