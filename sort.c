#include <stdio.h>
#include "sort.h"

void MoveAll(struct tQueue *dst, struct tQueue *src)
{
    while (src->head != NULL)
        QueueAppendNode(dst, QueueTakeNode(src));
}

void SortSelection(struct tQueue *queue)
{
    struct tQueue sorted;
    struct tNode *p, *min;

    QueueInit(&sorted);

    while (queue->head != NULL)
    {
        min = queue->head;

        for (p = min->next; p != NULL; p = p->next)
            if (p->value < min->value)
                min = p;

        while (queue->head != min)
            QueueAppendNode(queue, QueueTakeNode(queue));

        QueueAppendNode(&sorted, QueueTakeNode(queue));
    }

    MoveAll(queue, &sorted);
}

void QuickSort(struct tQueue *queue)
{
    struct tQueue less, equal, greater;
    struct tNode *p;
    int count = 0;
    int i, pivot;

    if (queue->head == NULL || queue->head->next == NULL)
        return;

    for (p = queue->head; p != NULL; p = p->next)
        count++;

    p = queue->head;
    for (i = 0; i < count / 2; i++)
        p = p->next;

    pivot = p->value;

    QueueInit(&less);
    QueueInit(&equal);
    QueueInit(&greater);

    while (queue->head != NULL)
    {
        p = QueueTakeNode(queue);

        if (p->value < pivot)
            QueueAppendNode(&less, p);
        else if (p->value > pivot)
            QueueAppendNode(&greater, p);
        else
            QueueAppendNode(&equal, p);
    }

    QuickSort(&less);
    QuickSort(&greater);

    MoveAll(queue, &less);
    MoveAll(queue, &equal);
    MoveAll(queue, &greater);
}
