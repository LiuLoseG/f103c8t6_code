
#include "alg_basic.h"

/**
    * @brief 快速求平方根的倒数
    * @param x 输入值
    * @return x的平方根的倒数
    * @note 该函数使用了著名的Fast Inverse Square Root算法，该算法通过位操作和牛顿迭代来快速计算平方根的倒数
            ，适用于需要高性能的场景，传感器数据处理。
 */

float invSqrt(float x)
{
    float halfx = 0.5f * x;
    float y = x;
    long i = *(long *)&y;
    i = 0x5f3759df - (i >> 1);
    y = *(float *)&i;
    y = y * (1.5f - (halfx * y * y));
    return y;
}