// C语言实现动态数组
#include "cvector.h"

/**
    * @brief 创建一个动态数组
    * @param size 数组成员的大小（字节）
    * @return 创建成功返回指向动态数组的指针，失败返回NULL
*/
cvector* cvector_create(const size_t size) {
    cvector* cv = (cvector*)malloc(sizeof(struct _cvector));

    if (!cv) return NULL;

    cv->cv_pdata = malloc(MIN_LEN * size);

    if (!cv->cv_pdata) {
        free(cv);
        return NULL;
    }

    cv->cv_size = size;
    cv->cv_tot_len = MIN_LEN;
    cv->cv_len = 0;

    return cv;
}

/**
    * @brief 销毁动态数组
    * @param cv 指向动态数组的指针
*/
void cvector_destroy(cvector* cv) {
    free(cv->cv_pdata);
    free(cv);
    return;
}

/**
    * @brief 获取动态数组的长度
    * @param cv 指向动态数组的指针
    * @return 返回数组的长度
*/
size_t cvector_length(cvector* cv) { return cv->cv_len; }

/**
    * @brief 向动态数组末尾添加元素
    * @param cv 指向动态数组的指针
    * @param memb 指向要添加的元素的指针
    * @return 返回指向添加元素的指针，失败返回NULL
*/
void* cvector_pushback(cvector* cv, void* memb) {
    if (cv->cv_len >= cv->cv_tot_len) {
        // void* pd_sav = cv->cv_pdata;
        // 以cv_tot_len为最小单位进行扩张，避免反复realloc
        cv->cv_tot_len <<= EXPANED_VAL;
        cv->cv_pdata = realloc(cv->cv_pdata, cv->cv_tot_len * cv->cv_size);
    }

    memcpy((char*)cv->cv_pdata + cv->cv_len * cv->cv_size, memb, cv->cv_size);
    cv->cv_len++;

    return (char*)cv->cv_pdata + (cv->cv_len - 1) * cv->cv_size;
}

/**
    * @brief 获取动态数组中指定位置的元素
    * @param cv 指向动态数组的指针
    * @param index 元素的索引
    * @return 返回指向指定位置元素的指针，失败返回NULL
*/
void* cvector_val_at(cvector* cv, size_t index) {
    return (char*)cv->cv_pdata + index * cv->cv_size;
}
