CC       = gcc
CFLAGS   = -std=c11 -Wall -Wextra
LDLIBS   = -lm
SANFLAGS = -fsanitize=address,undefined -g

OBJS = main.o sensor.o fsm.o store.o aux.o report.o iom361_r4.o

LIB_SRCS = sensor.c fsm.c store.c aux.c report.c iom361_r4.c
HEADERS  = sensor.h fsm.h store.h aux.h report.h iom361_r4.h

TEST_SRCS = $(wildcard tests/test_*.c)
TEST_BINS = $(TEST_SRCS:.c=)

.PHONY: all test clean

all: charger

charger: $(OBJS)
	$(CC) $(CFLAGS) -o charger $(OBJS) $(LDLIBS)

main.o: main.c sensor.h fsm.h store.h aux.h report.h iom361_r4.h
	$(CC) $(CFLAGS) -c main.c

sensor.o: sensor.c sensor.h iom361_r4.h
	$(CC) $(CFLAGS) -c sensor.c

fsm.o: fsm.c fsm.h
	$(CC) $(CFLAGS) -c fsm.c

store.o: store.c store.h sensor.h fsm.h iom361_r4.h
	$(CC) $(CFLAGS) -c store.c

aux.o: aux.c aux.h
	$(CC) $(CFLAGS) -c aux.c

report.o: report.c report.h store.h sensor.h fsm.h iom361_r4.h
	$(CC) $(CFLAGS) -c report.c

iom361_r4.o: iom361_r4.c iom361_r4.h
	$(CC) $(CFLAGS) -c iom361_r4.c

tests/test_%: tests/test_%.c $(LIB_SRCS) $(HEADERS)
	$(CC) $(CFLAGS) $(SANFLAGS) -o $@ $< $(LIB_SRCS) $(LDLIBS)

test: $(TEST_BINS)
	@total_p=0; total_f=0; \
	for t in $(TEST_BINS); do \
		out=$$(./$$t 2>&1); status=$$?; \
		echo "$$out"; \
		line=$$(echo "$$out" | grep -E '[0-9]+ passed, [0-9]+ failed' | tail -n 1); \
		p=$$(echo "$$line" | sed -E 's/.* ([0-9]+) passed.*/\1/'); \
		f=$$(echo "$$line" | sed -E 's/.* ([0-9]+) failed.*/\1/'); \
		if [ -z "$$line" ]; then p=0; f=1; echo "CRASH: $$t printed no summary"; fi; \
		if [ $$status -ne 0 ] && [ $$f -eq 0 ]; then f=1; echo "ERROR: $$t exited with $$status"; fi; \
		total_p=$$((total_p + p)); total_f=$$((total_f + f)); \
	done; \
	echo "TOTAL: $$total_p passed, $$total_f failed"; \
	[ $$total_f -eq 0 ]

clean:
	rm -f charger $(OBJS) $(TEST_BINS)
	rm -rf tests/*.dSYM