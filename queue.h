#ifndef QUEUE_H
#define QUEUE_H

struct tNode
{
    int value;
    struct tNode *next;
};

struct tQueue
{
    struct tNode *head;
    struct tNode *tail;
};

void QueueInit(struct tQueue *q);
struct tNode *QueueTakeNode(struct tQueue *q);
void QueueAppendNode(struct tQueue *q, struct tNode *node);
int QueueInsert(struct tQueue *q, int value);
int QueueDelete(struct tQueue *q, int *value);
void QueuePrint(struct tQueue *q);
int QueueFillFromString(struct tQueue *q, char *str);
void QueueClear(struct tQueue *q);
#endif
