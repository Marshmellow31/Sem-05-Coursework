#include <iostream>
#include <vector>
using namespace std;

int main() {
    int m;
    cout << "Enter number of data bits: ";
    cin >> m;

    vector<int> data(m);
    cout << "Enter data bits: ";
    for (int i = 0; i < m; i++)
        cin >> data[i];

    int r = 0;
    while ((1 << r) < m + r + 1)
        r++;

    int n = m + r;
    vector<int> h(n + 1, 0);

    int j = 0;

    for (int i = 1; i <= n; i++) {
        if ((i & (i - 1)) != 0)
            h[i] = data[j++];
    }

    for (int p = 1; p <= n; p <<= 1) {
        int parity = 0;

        for (int i = 1; i <= n; i++) {
            if ((i & p) && i != p)
                parity ^= h[i];
        }

        h[p] = parity;
    }

    cout << "Hamming Code: ";
    for (int i = 1; i <= n; i++)
        cout << h[i];

    cout << endl;

    return 0;
}
