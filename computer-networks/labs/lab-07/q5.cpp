#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Receiver function for Go-Back-N
// Note: Go-Back-N receiver window size is ALWAYS 1.
// It only accepts packets in strict sequential order!
int receiver(int received_seq_num, int& expected_seq_num) {
    cout << "  [Receiver] Expecting packet: " << expected_seq_num
         << ", Received packet: " << received_seq_num << endl;

    if (received_seq_num == expected_seq_num) {
        cout << "  [Receiver] Packet " << received_seq_num << " is in order! ACCEPTED." << endl;
        int ack = expected_seq_num;
        expected_seq_num++; // Increment expectation for next in-order packet
        cout << "  [Receiver] Sending Cumulative ACK for packet: " << ack << endl;
        return ack;
    } else {
        cout << "  [Receiver] Packet " << received_seq_num << " is OUT OF ORDER! REJECTED." << endl;
        // Cumulative ACK for highest in-order packet received so far
        return expected_seq_num - 1;
    }
}

// Helper to print sender window status
void printStatus(int base, int next_seq_num, int window_size, int total_packets) {
    cout << "  Window: [ ";
    for (int i = base; i < base + window_size && i < total_packets; i++) {
        cout << "P" << i << " ";
    }
    cout << "]  (base = " << base << ", next_seq_num = " << next_seq_num << ")" << endl;
}

// Sender function for Go-Back-N
void sender(int total_packets, int sender_window_size, int receiver_window_size) {
    int base = 0;           // Oldest unacknowledged packet
    int next_seq_num = 0;   // Next packet ready to send
    int expected_seq_num = 0; // State at receiver

    cout << "=============================================" << endl;
    cout << "  Question 5: Basic Go-Back-N (No Loss)" << endl;
    cout << "  Sender Window Size (N) : " << sender_window_size << endl;
    cout << "  Receiver Window Size   : " << receiver_window_size << endl;
    cout << "  Total Packets          : " << total_packets << endl;
    cout << "=============================================" << endl << endl;

    // Loop until all packets are acknowledged (base reaches total_packets)
    while (base < total_packets) {
        cout << "--- Sender Status before sending ---" << endl;
        printStatus(base, next_seq_num, sender_window_size, total_packets);

        // Step 1: Send as many packets as the window permits (next_seq_num < base + N)
        vector<int> sent_packets;
        while (next_seq_num < base + sender_window_size && next_seq_num < total_packets) {
            cout << "[Sender] Transmitting packet P" << next_seq_num << endl;
            sent_packets.push_back(next_seq_num);
            next_seq_num++;
        }
        cout << endl;

        // Step 2: Receiver processes each sent packet
        int num_sent = sent_packets.size();
        for (int i = 0; i < num_sent; i++) {
            int pkt = sent_packets[i];
            int ack = receiver(pkt, expected_seq_num);

            cout << "[Sender] Received ACK for packet P" << ack << endl;

            // In Go-Back-N, cumulative ACK moves base to ack + 1
            if (ack >= base) {
                base = ack + 1;
                cout << ">>> Base advanced to " << base << "! Sender window slides forward. <<<" << endl;
            }
            printStatus(base, next_seq_num, sender_window_size, total_packets);
            cout << endl;
        }
    }

    cout << "All " << total_packets << " packets successfully transferred and acknowledged!" << endl;
}

int main() {
    int total_packets = 8;
    int sender_window_size = 4;
    int receiver_window_size = 1;

    sender(total_packets, sender_window_size, receiver_window_size);

    return 0;
}
