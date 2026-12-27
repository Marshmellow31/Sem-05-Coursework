#include <iostream>
#include <iomanip>
#include <bitset>
using namespace std;

int main() {
    unsigned int data[] = {
        0x466F,
        0x726F,
        0x757A,
        0x616E
    };

    int n = 4;
    unsigned int sum = 0;

    cout << "Binary values:\n";

    for (int i = 0; i < n; i++) {
        cout << hex << uppercase << setw(4) << setfill('0') << data[i];
        cout << " = " << bitset<16>(data[i]) << endl;

        sum += data[i];

        if (sum > 0xFFFF) {
            sum = (sum & 0xFFFF) + (sum >> 16);
        }
    }

    unsigned int checksum = (~sum) & 0xFFFF;

    cout << "\nFinal Sum (Hex) = " << hex << uppercase << setw(4)
         << setfill('0') << sum << endl;
    cout << "Checksum (Hex) = " << hex << uppercase << setw(4)
         << setfill('0') << checksum << endl;

    return 0;
}
