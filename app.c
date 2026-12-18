#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "queue.h"
#include "sort.h"
#include "fileio.h"
#include "app.h"

int ReadAnswer(void)
{
    char *row;
    int answer, status;
    while ((status = ReadRow(stdin, &row)) == 1)
    {
        answer = strcmp(row, "да") == 0 || strcmp(row, "Да") == 0;
        if (answer || strcmp(row, "нет") == 0 ||
            strcmp(row, "Нет") == 0)
        {
            free(row);
            return answer;
        }
        free(row);
        printf("Введите да или нет: ");
    }
    return 0;
}

int RunInteractive(void)
{
    struct tQueue queue;
    char *row, *filename;
    int count, status, err;

    do
    {
        printf("Введите целые числа через пробел:\n");
        status = ReadRow(stdin, &row);
        if (status != 1)
            return status < 0;

        QueueInit(&queue);
        count = QueueFillFromString(&queue, row);
        free(row);
        if (count < 0)
        {
            QueueClear(&queue);
            fprintf(stderr, "Не удалось создать очередь.\n");
            return 1;
        }
        if (count == 0)
            printf("Не введено ни одного числа.\n");
        else
        {
            printf("Исходный ряд:\n");
            QueuePrint(&queue);
            printf("Введите имя файла для сохранения: ");
            status = ReadRow(stdin, &filename);
            if (status != 1)
            {
                QueueClear(&queue);
                return status < 0;
            }
            err = FileWriteQueue(filename, &queue, "w");
            SortSelection(&queue);
            printf("Отсортированный ряд:\n");
            QueuePrint(&queue);
            if (err == 0)
                err = FileWriteQueue(filename, &queue, "a");
            if (err == 0)
                printf("Оба ряда сохранены в %s\n", filename);
            free(filename);
        }
        QueueClear(&queue);
        printf("Повторить работу? (да/нет): ");
    } while (ReadAnswer());
    return 0;
}

int RunFileMode(char *filename)
{
    char *first, *second;
    int rows = FileLoadRows(filename, &first, &second);
    if (rows != 2)
    {
        fprintf(stderr, "Файл должен содержать два сохраненных ряда.\n");
        free(first);
        free(second);
        return 1;
    }
    printf("Предыдущий введенный ряд:\n%s\n", first);
    printf("Отсортированный ряд:\n%s\n", second);
    free(first);
    free(second);
    return 0;
}
