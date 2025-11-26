#ifndef MYLIST_H
#define MYLIST_H
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

/**********************数组FIFO********************/
#define MAX_SIZE 100    // 数组最大大小

//数组类型FIFO队列
typedef struct {
    int data[MAX_SIZE];
    int front, rear;
} ArrList;

// 数组类型FIFO队列测试
void testArrList(void);

/**********************链表FIFO********************/
//FIFO数据结构体
typedef struct {
    uint32_t studentID;
    char name[20];
    uint8_t age;
} FIFOData;

//定义链表节点
typedef struct Node {
    FIFOData data;
    struct Node *next;
} Node;
//定义链表FIFO队列  
typedef struct {
    Node *front, *rear;
    int count; // 统计链表中数据个数
} FIFO;

//链表FIFO队列测试
void testFIFO(void);

#endif // MYLIST_H

