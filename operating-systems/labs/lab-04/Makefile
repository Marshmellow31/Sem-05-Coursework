CC = gcc
CFLAGS = -Wall -Wextra -std=c11

PROGRAMS = q01_fcfs q02_sjf q03_priority q04_round_robin \
	q05_priority_round_robin q06_arrival_time

all: $(PROGRAMS)

%: codes/%.c
	$(CC) $(CFLAGS) $< -o $@

run: all
	./q01_fcfs tasks.txt
	./q02_sjf tasks.txt
	./q03_priority tasks.txt
	./q04_round_robin tasks.txt
	./q05_priority_round_robin tasks.txt
	./q06_arrival_time tasks_arrival.txt

clean:
	rm -f $(PROGRAMS)

.PHONY: all run clean

clean:
	rm -f $(PROGRAMS)

.PHONY: all run clean
