#include <stdio.h>
#include "myList.h"

/************************数组FIFO**************************/
//初始化数组类型FIFO队列    
void initArrList(ArrList *queue) 
{
    queue->front = queue->rear = 0;
}

//判断队列是否为空
int isEmptyArrList(ArrList *queue) 
{
    return (queue->front == queue->rear);
}

//判断队列是否已满
int isFullArrList(ArrList *queue) 
{
    return ((queue->rear + 1) % MAX_SIZE == queue->front);
}

//入队操作
void enqueueArrList(ArrList *queue, int value) 
{
    if (isFullArrList(queue)) 
    {
        printf("队列已满，无法入队\n");
        return;
    }
    queue->data[queue->rear] = value;   //将value入队
    queue->rear = (queue->rear + 1) % MAX_SIZE; //将队尾指针后移一位
}

//出队操作
void dequeueArrList(ArrList *queue, int *value) 
{
    if (isEmptyArrList(queue)) 
    {
        printf("队列已空，无法出队\n"); 
        return;
    }
    *value = queue->data[queue->front]; //将队头元素赋值给value
    queue->front = (queue->front + 1) % MAX_SIZE; //将队头指针后移一位
}

//数组类型FIFO队列测试
void testArrList(void) 
{
    ArrList queue;
    initArrList(&queue);

    printf("入队操作: 10, 20, 30\n");
    enqueueArrList(&queue, 10);
    enqueueArrList(&queue, 20);
    enqueueArrList(&queue, 30);

    int value;
    dequeueArrList(&queue, &value);
    printf("出队操作: %d\n", value);

    dequeueArrList(&queue, &value);
    printf("出队操作: %d\n", value);

    printf("队列是否为空: %d\n", isEmptyArrList(&queue));
    printf("队列是否已满: %d\n", isFullArrList(&queue));
}

/***************************链表FIFO********************************/
//初始化队列
void initFIFO(FIFO *queue) 
{
    queue->front = queue->rear = NULL;  // 初始化队头队尾指针为空
    queue->count = 0; // 初始化计数器为0
}

//判断队列是否为空
int isEmptyFIFO(FIFO *queue) 
{
    return (queue->front == NULL);  // 队头队尾指针都为空时队列为空
}

//入队操作
bool enqueueFIFO(FIFO *queue, FIFOData message) 
{
    Node *newNode = (Node *)malloc(sizeof(Node));   // 申请新节点内存
    if (newNode == NULL) 
    {
        printf("内存分配失败，无法入队\n");
        return false;
    }
    newNode->data = message;    // 将message赋值给新节点数据域
    newNode->next = NULL;    // 新节点next指针指向NULL

    if (isEmptyFIFO(queue))     // 如果队列为空
    {
        queue->front = queue->rear = newNode; // 如果队列为空，新节点同时为队头队尾
    } 
    else 
    {
        queue->rear->next = newNode; // 将新节点链接到队尾
        queue->rear = newNode; // 更新队尾指针
    }
    queue->count++; // 入队成功后增加计数器
    return true;
}

//出队操作
bool dequeueFIFO(FIFO *queue, FIFOData *message) 
{
    if (isEmptyFIFO(queue))     // 如果队列为空
    {
        printf("队列已空，无法出队\n");
        return false;
    }
    Node *temp = queue->front;  // 临时指针指向队头节点
    *message = temp->data;  // 将队头节点数据赋值给message
    queue->front = queue->front->next; // 更新队头指针  
    if (queue->front == NULL) 
    {
        queue->rear = NULL; // 如果队头为空，队尾也为空 
    }
    free(temp);
    queue->count--; // 出队成功后减少计数器
    return true;
}

//销毁队列
void destroyFIFO(FIFO *queue) 
{
    while (!isEmptyFIFO(queue)) 
    {
        FIFOData message;
        dequeueFIFO(queue, &message);
        printf("\t销毁: %d, %s, %d (剩余: %d个)\n", message.studentID, message.name, message.age, queue->count);
    }
}

//FIFO测试
void testFIFO(void) 
{
    FIFO queue;
    initFIFO(&queue);

    printf("\t入队操作: 1001, 1002, 1003\n");
    printf("\t入队操作: 张三, 李四, 王五\n");
    printf("\t入队操作: 18,   19,   20\n"); 
    enqueueFIFO(&queue, (FIFOData){1001, "张三", 18});
    enqueueFIFO(&queue, (FIFOData){1002, "李四", 19});
    enqueueFIFO(&queue, (FIFOData){1003, "王五", 20});
    printf("\t队列中数据个数: %d\n", queue.count);
    

    FIFOData message;
    dequeueFIFO(&queue, &message);
    printf("\t出队操作: %d, %s, %d\n", message.studentID, message.name, message.age);    
    dequeueFIFO(&queue, &message);
    printf("\t出队操作: %d, %s, %d\n", message.studentID, message.name, message.age); 
    printf("\t队列中数据个数: %d\n", queue.count);

    printf("\t队列中数据个数: %d\n", queue.count);
    printf("\t队列是否为空: %s\n", isEmptyFIFO(&queue) ? "是" : "否");

    printf("\t开始销毁队列...\n");
    destroyFIFO(&queue);

    printf("\t队列是否为空: %s\n", isEmptyFIFO(&queue) ? "是" : "否");
}


