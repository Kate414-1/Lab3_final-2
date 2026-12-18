#include <stdio.h>
#include <time.h>
#include "queue.h"
#include "sort.h"
#include "fileio.h"
#include "benchmark.h"
#define REPEATS 3

int BenchmarkRun(char *filename)
{
    struct tQueue queue, queue_copy;
    struct tNode *p;
    clock_t t1, t2;
    double t_select = 0.0, t_quick = 0.0;
    int count = 0, i;

    for (i = 0; i < REPEATS; i++)
    {
        QueueInit(&queue);
        QueueInit(&queue_copy);
        count = FileLoadNumbers(filename, &queue);
        if (count <= 0)
        {
            QueueClear(&queue);
            fprintf(stderr, "Cannot load nonempty data: %s\n", filename);
            return 1;
        }

        for (p = queue.head; p != NULL; p = p->next)
        {
            if (QueueInsert(&queue_copy, p->value) != 0)
            {
                QueueClear(&queue);
                QueueClear(&queue_copy);
                fprintf(stderr, "Not enough memory.\n");
                return 1;
            }
        }

        t1 = clock();
        SortSelection(&queue);
        t2 = clock();
        if (t1 == (clock_t)-1 || t2 == (clock_t)-1)
        {
            QueueClear(&queue);
            QueueClear(&queue_copy);
            return 1;
        }
        t_select += (double)(t2 - t1) / CLOCKS_PER_SEC;

        t1 = clock();
        QuickSort(&queue_copy);
        t2 = clock();
        if (t1 == (clock_t)-1 || t2 == (clock_t)-1)
        {
            QueueClear(&queue);
            QueueClear(&queue_copy);
            return 1;
        }
        t_quick += (double)(t2 - t1) / CLOCKS_PER_SEC;

        QueueClear(&queue);
        QueueClear(&queue_copy);
    }

    printf("%d,%.9f,%.9f\n", count, t_select / REPEATS,
           t_quick / REPEATS);
    return 0;
}

int RunBenchmark(int argc, char *argv[])
{
    int i, err = 0;
    printf("N,Selection_s,Quick_s\n");
    for (i = 2; i < argc; i++)
        if (BenchmarkRun(argv[i]) != 0)
            err = 1;
    return err;
}
