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

int main() {
    int n, m;
    readSize(n, m);
    Matrix allocation = readMatrix(n, m, "Allocation");
    Matrix request = readMatrix(n, m, "Request");
    Resources work = readVector(m, "Available");
    vector<bool> finish(n, false);
    // A process holding no resources cannot belong to a resource cycle.
    for (int i = 0; i < n; ++i) {
        bool holdsResource = false;
        for (int j = 0; j < m; ++j)
            if (allocation[i][j] != 0) holdsResource = true;
        finish[i] = !holdsResource;
    }
    bool progress = true;
    while (progress) {
        progress = false;
        for (int i = 0; i < n; ++i) {
            if (!finish[i] && fits(request[i], work)) {
                for (int j = 0; j < m; ++j) work[j] += allocation[i][j];
                finish[i] = true;
                progress = true;
            }
        }
    }
    bool deadlock = false;
    for (bool done : finish) if (!done) deadlock = true;
    if (!deadlock) cout << "No deadlock detected.\n";
    else {
        cout << "Deadlock detected. Processes involved: ";
        for (int i = 0; i < n; ++i) if (!finish[i]) cout << 'P' << i << ' ';
        cout << '\n';
    }
}
