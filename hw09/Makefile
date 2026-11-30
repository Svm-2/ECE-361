
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -pedantic -g
SAN = -fsanitize=address,undefined -fno-omit-frame-pointer

TARGET = test_ht
OBJS = ht.o tests/test_ht.o

.PHONY: all test memcheck clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

ht.o: ht.c ht.h
	$(CC) $(CFLAGS) -c ht.c -o ht.o

tests/test_ht.o: tests/test_ht.c ht.h
	$(CC) $(CFLAGS) -c tests/test_ht.c -o tests/test_ht.o

test: $(TARGET)
	./$(TARGET)

memcheck: tests/test_ht.c ht.c ht.h
	$(CC) $(CFLAGS) $(SAN) -o test_ht_san tests/test_ht.c ht.c
	./test_ht_san

clean:
	rm -f $(TARGET) test_ht_san $(OBJS)
