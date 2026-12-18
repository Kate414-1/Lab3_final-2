#include <stdio.h>
#include <string.h>
#include "app.h"
#include "benchmark.h"

int main(int argc, char *argv[])
{
    if (argc == 1)
        return RunInteractive();
    if (argc == 3 && strcmp(argv[1], "--file") == 0)
        return RunFileMode(argv[2]);
    if (argc >= 3 && strcmp(argv[1], "--benchmark") == 0)
        return RunBenchmark(argc, argv);

    fprintf(stderr, "Команды:\n  %s\n  %s --file filename\n"
                    "  %s --benchmark file1 file2 ...\n",
            argv[0], argv[0], argv[0]);
    return 1;
}
