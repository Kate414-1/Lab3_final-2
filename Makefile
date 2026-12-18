TARGET = lab3

.PHONY: all clean

all: $(TARGET)

clean:
	rm -f $(TARGET) *.o

main.o: main.c app.h benchmark.h
	gcc -c -o main.o main.c

app.o: app.c app.h queue.h sort.h fileio.h
	gcc -c -o app.o app.c

queue.o: queue.c queue.h
	gcc -c -o queue.o queue.c

sort.o: sort.c sort.h queue.h
	gcc -c -o sort.o sort.c

fileio.o: fileio.c fileio.h queue.h
	gcc -c -o fileio.o fileio.c

benchmark.o: benchmark.c benchmark.h queue.h sort.h fileio.h
	gcc -c -o benchmark.o benchmark.c

$(TARGET): main.o app.o queue.o sort.o fileio.o benchmark.o
	gcc -o $(TARGET) main.o app.o queue.o sort.o fileio.o benchmark.o

