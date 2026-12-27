CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c11
PTHREAD = -pthread

PROGRAMS = q01_pid_ppid q02_parent_child q03_fork_return q04_multiple_forks \
	q05_wait q06_exec q07_two_children_exec q08_parent_child_exec \
	q09_fibonacci_thread q10_prime_thread q11_statistics_threads all_questions

all: $(PROGRAMS)

q09_fibonacci_thread q10_prime_thread q11_statistics_threads all_questions: CFLAGS += $(PTHREAD)

%: src/%.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(PROGRAMS)

.PHONY: all clean
