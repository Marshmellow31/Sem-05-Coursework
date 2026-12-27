#include <iostream>
#include <vector>
#include <limits>
using namespace std;

using Matrix = vector<vector<long long>>;
using Resources = vector<long long>;

// Read non-negative integers; reject missing or malformed input.
long long readNumber() {
    long long value;
    if (!(cin >> value) || value < 0 || value > 1000000000LL) {
        cerr << "Invalid input: use integers from 0 to 1000000000.\n";
        exit(1);
    }
    return value;
}

void readSize(int &n, int &m) {
    cout << "Enter number of processes and resource types:\n";
    n = static_cast<int>(readNumber());
    m = static_cast<int>(readNumber());
    if (n < 1 || n > 100 || m < 1 || m > 100) {
        cerr << "Invalid size: use 1 to 100.\n";
        exit(1);
    }
}

Matrix readMatrix(int n, int m, const char *name) {
    cout << "Enter " << name << " matrix (" << n << " rows):\n";
    Matrix a(n, Resources(m));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) a[i][j] = readNumber();
    return a;
}

Resources readVector(int m, const char *name) {
    cout << "Enter " << name << " vector:\n";
    Resources a(m);
    for (int j = 0; j < m; ++j) a[j] = readNumber();
    return a;
}

void printVector(const Resources &a) {
    for (long long value : a) cout << value << ' ';
    cout << '\n';
}

bool fits(const Resources &a, const Resources &b) {
    for (size_t j = 0; j < a.size(); ++j)
        if (a[j] > b[j]) return false;
    return true;
}

Matrix calculateNeed(const Matrix &allocation, const Matrix &maximum) {
    Matrix need = maximum;
    for (size_t i = 0; i < need.size(); ++i)
        for (size_t j = 0; j < need[i].size(); ++j) {
            if (maximum[i][j] < allocation[i][j]) {
                cerr << "Invalid input: Maximum is less than Allocation.\n";
                exit(1);
            }
            need[i][j] -= allocation[i][j];
        }
    return need;
}

// A process can finish when its remaining need fits in Work.
bool safe(const Matrix &allocation, const Matrix &need,
          Resources work, vector<int> &sequence) {
    vector<bool> finish(allocation.size(), false);
    sequence.clear();
    bool progress = true;
    while (progress) {
        progress = false;
        for (size_t i = 0; i < allocation.size(); ++i) {
            if (!finish[i] && fits(need[i], work)) {
                for (size_t j = 0; j < work.size(); ++j)
                    work[j] += allocation[i][j];
                finish[i] = true;
                sequence.push_back(static_cast<int>(i));
                progress = true;
            }
        }
    }
    return sequence.size() == allocation.size();
}

void printSequence(const vector<int> &sequence) {
    cout << "Safe sequence: ";
    for (size_t i = 0; i < sequence.size(); ++i) {
        if (i) cout << " -> ";
        cout << 'P' << sequence[i];
    }
    cout << '\n';
}

int main() {
    int n, m;
    readSize(n, m);
    Matrix allocation = readMatrix(n, m, "Allocation");
    Matrix maximum = readMatrix(n, m, "Maximum");
    Resources available = readVector(m, "Available");
    Matrix need = calculateNeed(allocation, maximum);
    cout << "Enter process number (0 to " << n - 1 << "):\n";
    int process = static_cast<int>(readNumber());
    if (process >= n) { cerr << "Invalid process number.\n"; return 1; }
    Resources request = readVector(m, "Request");
    if (!fits(request, need[process])) {
        cout << "Denied: request exceeds the remaining need.\n";
        return 0;
    }
    if (!fits(request, available)) {
        cout << "Wait: resources are not currently available.\n";
        return 0;
    }
    // Tentatively allocate, then check safety.
    for (int j = 0; j < m; ++j) {
        available[j] -= request[j];
        allocation[process][j] += request[j];
        need[process][j] -= request[j];
    }
    vector<int> sequence;
    if (safe(allocation, need, available, sequence)) {
        cout << "Request GRANTED. System remains SAFE.\n";
        printSequence(sequence);
    } else {
        // Roll back all tentative changes.
        for (int j = 0; j < m; ++j) {
            available[j] += request[j];
            allocation[process][j] -= request[j];
            need[process][j] += request[j];
        }
        cout << "Denied: request would make the system UNSAFE.\n";
        cout << "Tentative allocation rolled back.\n";
    }
    cout << "Available resources:\n";
    printVector(available);
    cout << "Allocation for P" << process << ":\n";
    printVector(allocation[process]);
}
