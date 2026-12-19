#include "circular_queue.h"

/**
    * @brief 创建一个循环队列
    * @param cq_size 队列中每个元素的大小（字节）
    * @param max_len 队列最多能容纳的元素个数
    * @return 创建成功返回指向循环队列的指针，失败返回NULL
*/
circular_queue* create_circular_queue(size_t cq_size, size_t max_len) {
    circular_queue* obj = static_cast<circular_queue*>(malloc(sizeof(circular_queue)));
    obj->cq_size = cq_size;
    obj->cq_len = 0;
    obj->cq_max_len = max_len;
    obj->cq_pdata = malloc(cq_size * max_len);
    obj->head = obj->tail = 0;
    return obj;
}

/**
    * @brief 将元素推入循环队列
    * @param obj 指向循环队列的指针
    * @param memb 指向要推入的元素的指针
*/
void circular_queue_push(circular_queue* obj, void* memb) {
    if (obj->cq_len + 1 > obj->cq_max_len) return;
    uint8_t* base = static_cast<uint8_t*>(obj->cq_pdata);
    void* tail_pointer = base + obj->tail * obj->cq_size;
    memcpy(tail_pointer, memb, obj->cq_size);
    obj->tail = (obj->tail + 1) % (obj->cq_max_len);
    obj->cq_len++;
}

/**
    * @brief 从循环队列中弹出元素
    * @param obj 指向循环队列的指针
    * @return 返回指向弹出元素的指针，如果队列为空则返回NULL
*/
void* circular_queue_pop(circular_queue* obj) {
    if (obj->cq_len == 0) return NULL;
    obj->cq_len--;
    uint8_t* base = static_cast<uint8_t*>(obj->cq_pdata);
    void* head_pointer = base + obj->head * obj->cq_size;
    obj->head = (obj->head + 1) % (obj->cq_max_len);
    return head_pointer;
}

/**
    * @brief 获取循环队列的前端元素
    * @param obj 指向循环队列的指针
    * @return 返回指向前端元素的指针，如果队列为空则返回NULL
*/
void* circular_queue_front(circular_queue* obj){
    if (obj->cq_len == 0) return NULL;
    uint8_t* base = static_cast<uint8_t*>(obj->cq_pdata);
    void* head_pointer = base + obj->head * obj->cq_size;
    return head_pointer;
}
