# CS 266 Lab 04 - CPU Scheduling

This folder contains one simple C program for every scheduling algorithm in the lab sheet.

## Programs

- `q01_fcfs` - First Come, First Served
- `q02_sjf` - Shortest Job First
- `q03_priority` - Priority Scheduling
- `q04_round_robin` - Round Robin with a 10 ms time quantum
- `q05_priority_round_robin` - Priority Scheduling with Round Robin
- `q06_arrival_time` - FCFS extension for different arrival times

## Compile all programs

```bash
make
```

## Run a program

```bash
./q01_fcfs tasks.txt
./q02_sjf tasks.txt
./q03_priority tasks.txt
./q04_round_robin tasks.txt
./q05_priority_round_robin tasks.txt
./q06_arrival_time tasks_arrival.txt
```

If no file name is supplied, Questions 1-5 use `tasks.txt` and Question 6 uses
`tasks_arrival.txt`.

The input formats are:

```text
task name, priority, CPU burst
task name, priority, CPU burst, arrival time
```
