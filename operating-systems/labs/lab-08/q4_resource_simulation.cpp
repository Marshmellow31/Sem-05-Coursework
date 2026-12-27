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

void display(const Matrix &allocation, const Resources &available) {
    cout << "Available: ";
    printVector(available);
    cout << "Allocation:\n";
    for (size_t i = 0; i < allocation.size(); ++i) {
        cout << 'P' << i << ": ";
        printVector(allocation[i]);
    }
}

int main() {
    int n, m;
    readSize(n, m);
    Matrix allocation = readMatrix(n, m, "Allocation");
    Resources available = readVector(m, "Available");
    display(allocation, available);
    while (true) {
        cout << "1=Request  2=Release  3=Display  0=Exit\n";
        int choice = static_cast<int>(readNumber());
        if (choice == 0) break;
        if (choice == 3) { display(allocation, available); continue; }
        if (choice != 1 && choice != 2) {
            cout << "Invalid menu choice.\n"; continue;
        }
        cout << "Enter process number (0 to " << n - 1 << "):\n";
        int process = static_cast<int>(readNumber());
        if (process >= n) { cerr << "Invalid process number.\n"; return 1; }
        Resources amount = readVector(m, "resource amount");
        if (choice == 1) {
            if (!fits(amount, available)) {
                cout << "Request denied: insufficient available resources.\n";
                continue;
            }
            for (int j = 0; j < m; ++j) {
                available[j] -= amount[j];
                allocation[process][j] += amount[j];
            }
            cout << "Request granted.\n";
        } else {
            if (!fits(amount, allocation[process])) {
                cout << "Release denied: amount exceeds process allocation.\n";
                continue;
            }
            for (int j = 0; j < m; ++j) {
                available[j] += amount[j];
                allocation[process][j] -= amount[j];
            }
            cout << "Resources released.\n";
        }
        display(allocation, available);
    }
}
