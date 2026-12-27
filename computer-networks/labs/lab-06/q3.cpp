#include <iostream>
#include <vector>
#include <string>
using namespace std;

string hammingCode(string data) {
    int m = data.length();

    int r = 0;
    while ((1 << r) < (m + r + 1)) {
        r++;
    }

    int total = m + r;

    // Positions are counted from 1, so index 0 is not used.
    vector<int> h(total + 1, 0);

    int j = 0;

    // Put data bits in positions that are not powers of 2.
    for (int i = 1; i <= total; i++) {
        if ((i & (i - 1)) != 0) {
            h[i] = data[m - 1 - j] - '0';
            j++;
        }
    }

    // Calculate each parity bit.
    for (int p = 1; p <= total; p *= 2) {
        int parity = 0;

        for (int i = 1; i <= total; i++) {
            if ((i & p) != 0 && i != p) {
                parity ^= h[i];
            }
        }

        h[p] = parity;
    }

    // Read the Hamming code from right to left.
    string result = "";

    for (int i = total; i >= 1; i--) {
        result += char(h[i] + '0');
    }

    return result;
}

int main() {
    string data;

    cout << "Enter data bits: ";
    cin >> data;

    string result = hammingCode(data);

    cout << "Hamming Code: " << result << endl;

    return 0;
}
