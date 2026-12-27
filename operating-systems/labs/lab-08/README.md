# Deadlock and resource allocation

The five C++ programs cover safe sequences, resource requests, deadlock detection, resource simulation and the need matrix. Each program has matching sample inputs in `inputs/`.

```bash
g++ -std=c++17 q1_bankers.cpp -o q1_bankers
./q1_bankers < inputs/q1_safe.txt
./q1_bankers < inputs/q1_unsafe.txt
```

Compare the two runs to see how the available resources affect the safe sequence.
