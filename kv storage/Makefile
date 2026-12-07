CC = gcc
CFLAGS = -Wall -Wextra -g

TARGET = kv
OBJS = main.o table.o storage.o

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c table.h storage.h
	$(CC) $(CFLAGS) -c main.c

table.o: table.c table.h
	$(CC) $(CFLAGS) -c table.c

storage.o: storage.c storage.h table.h
	$(CC) $(CFLAGS) -c storage.c

clean:
	rm -f $(OBJS) $(TARGET)
