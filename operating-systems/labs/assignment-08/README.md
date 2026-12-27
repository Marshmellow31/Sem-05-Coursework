# Assignment 8: Memory Management

Five interactive C programs.

## Run from the terminal

```bash
./run.sh 1
```

Replace `1` with `2`, `3`, `4`, or `5`. The script compiles and starts that
program. Run `./run.sh` without a number to see a menu. Requires GCC.
Compiled programs can also be started directly, for example `./q1`.

To compile manually:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic q1.c -o q1
./q1
```

Use whole numbers that fit in a C `int`. Sizes and addresses must use the
same unit; Q4 uses bytes. Counts are limited to 100 for simple arrays.

## Programs and sample inputs

### Q1: Simple MMU (`q1.c`)

Physical address = base + logical offset, provided `0 <= offset < size`.
Enter base and process size, then a logical address:

```text
1000 500
120
```

Result: physical address `1120`. An offset of `500` is outside this process.

### Q2: Base and limit protection (`q2.c`)

Each process has its own base and size. Select a process, then try a logical
address. Process numbers start at 1. Enter process number `0` to exit.
This simulates hardware protection; it does not access real memory.

```text
2
1000 500
3000 200
1
499
2
200
0
```

P1 allows offset 499 (physical 1499); P2 rejects offset 200.
Overlapping process memory regions are rejected.

### Q3: First-Fit, Best-Fit, Worst-Fit (`q3.c`)

Enter block count, block sizes, process count, then process sizes.
All three strategies run on fresh copies of the same free blocks.
Allocations split blocks, so later processes can use the remaining space.
Equal-size choices use the first matching block.

```text
5
100 500 200 300 600
4
212 417 112 426
```

First-Fit assigns blocks 2, 5, 2, then fails for P4.
Best-Fit assigns blocks 4, 2, 3, 5.
Worst-Fit assigns blocks 5, 2, 5, then fails for P4.

### Q4: Paging (`q4.c`)

Enter physical memory size, page/frame size, and process size. Supply one
distinct frame number for each process page. Page and frame numbers start
at 0. Enter logical addresses repeatedly; `-1` exits.

```text
4096 1024 2500
2 0 3
1500
2499
2500
-1
```

Address 1500 maps to page 1, offset 476, frame 0, physical address 476.
Address 2499 maps to physical address 3523. Address 2500 is rejected.
Only complete frames are usable if memory size is not a multiple of frame size.

### Q5: Internal and external fragmentation (`q5.c`)

The same input is used in two separate First-Fit scenarios:

- Fixed partitions: one process takes a whole partition. Unused space inside
  occupied partitions is internal fragmentation. Completely free partitions
  are reported separately.
- Variable allocation: blocks represent distinct free holes separated by
  occupied memory. Allocation takes exactly the requested size. External
  fragmentation prevents a request when total free memory is sufficient,
  but no single hole is large enough. Separate holes are not merged.

```text
3
100 200 300
4
90 180 250 70
```

Fixed partitions: internal fragmentation is 80; P4 cannot be allocated.
Variable allocation: remaining holes are 10, 20, 50 (total 80), so P4's
request for 70 fails due to external fragmentation.
The program reports total free memory and largest hole; free memory outside
the largest hole is a descriptive measure, not a universal fragmentation formula.
