#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    // Hexadecimal data words for which we want to find the checksum
    unsigned short data[] = {
        0x4500, 0x001c, 0x0001, 0x0000,
        0x0411, 0x0000, 0x0a0c, 0x0e05,
        0x0c06, 0x0709
    };

    unsigned long sum = 0;
    int total_elements = 10;

    // Add all the hexadecimal words
    for (int i = 0; i < total_elements; i++) {
        sum += data[i];
    }

    // Add the carry bits back until the sum becomes 16 bits
    while (sum >> 16) {
        sum = (sum & 0xffff) + (sum >> 16);
    }

    // Invert all bits to get the final checksum
    unsigned short checksum = ~sum;

    cout << "Calculated checksum: 0x"
         << hex << nouppercase << setw(4) << setfill('0')
         << checksum << endl;

    return 0;
}
