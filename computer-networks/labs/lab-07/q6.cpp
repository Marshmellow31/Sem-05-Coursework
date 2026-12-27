#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

// Helper to print current window
void printWindow(int base, int window_size, int total_packets) {
    cout << "  Current Sender Window: [ ";
    for (int i = base; i < base + window_size && i < total_packets; i++) {
        cout << "P" << i << " ";
    }
    cout << "]" << endl;
}

int main() {
    int total_packets = 8;
    int sender_window_size = 4;
    int receiver_window_size = 1; // Strict Go-Back-N: receiver window is 1
    double loss_prob = 0.3;       // 30% chance of packet loss

    // Seed random number generator
    srand(time(0));

    int base = 0;             // Oldest unacknowledged packet
    int next_seq_num = 0;     // Next packet to transmit
    int expected_seq_num = 0; // Next in-order packet receiver expects
    int retry_counter = 0;    // Tracks retransmissions
    const int MAX_RETRIES = 5;

    cout << "==========================================================" << endl;
    cout << "  Question 6: Go-Back-N with Loss and Retransmission" << endl;
    cout << "  Sender Window Size (N)   : " << sender_window_size << endl;
    cout << "  Receiver Window Size     : " << receiver_window_size << endl;
    cout << "  Total Packets            : " << total_packets << endl;
    cout << "  Simulated Loss Rate      : " << (loss_prob * 100) << "%" << endl;
    cout << "==========================================================" << endl << endl;

    // Outer loop runs until all packets are acknowledged
    while (base < total_packets) {
        printWindow(base, sender_window_size, total_packets);
        cout << "[Sender] Base = " << base << ", Next sequence number = " << next_seq_num << endl;

        // Step 1: Transmit all available packets in the current window
        vector<int> current_window_packets;
        while (next_seq_num < base + sender_window_size && next_seq_num < total_packets) {
            cout << "[Sender] Transmitting packet P" << next_seq_num << endl;
            current_window_packets.push_back(next_seq_num);
            next_seq_num++;
        }
        cout << endl;

        // Step 2: Simulate channel transmission & receiver processing
        bool timeout_occurred = false;
        int first_lost_packet = -1;
        int num_packets = current_window_packets.size();

        for (int i = 0; i < num_packets; i++) {
            int pkt = current_window_packets[i];

            // Decide whether this packet is lost in the channel
            double r = (double)rand() / RAND_MAX;
            bool is_lost = (r < loss_prob && retry_counter < MAX_RETRIES);

            // Once one packet in the window is lost, all following packets are out of order
            if (is_lost && !timeout_occurred) {
                cout << "  *** [CHANNEL ALERT] Packet P" << pkt << " was DROPPED (Lost in transit)! ***" << endl;
                timeout_occurred = true;
                first_lost_packet = pkt;
                continue; // Packet never reached the receiver
            }

            if (timeout_occurred) {
                // Subsequent packets reach the receiver, but receiver window = 1!
                cout << "  [Receiver] Packet P" << pkt << " received, but expected P" << expected_seq_num << "." << endl;
                cout << "             -> DISCARDED out-of-order packet P" << pkt << "!" << endl;
                cout << "             -> Re-sending Duplicate ACK for last good packet: P"
                     << (expected_seq_num - 1) << endl;
            } else {
                // Packet arrived safely and in order
                if (pkt == expected_seq_num) {
                    cout << "  [Receiver] Packet P" << pkt << " received in order! ACCEPTED." << endl;
                    expected_seq_num++;
                    cout << "  [Receiver] Sending Cumulative ACK for P" << pkt << endl;

                    // Sender processes ACK and advances base
                    base = expected_seq_num;
                    retry_counter = 0; // Reset retry counter on successful progress
                }
            }
        }

        cout << endl;

        // Step 3: Handle Timeout and Go-Back-N Retransmission
        if (timeout_occurred) {
            retry_counter++;
            cout << "[Sender] !!! TIMEOUT OCCURRED for Packet P" << first_lost_packet << " !!!" << endl;
            cout << "[Sender] (Retry attempt " << retry_counter << " of " << MAX_RETRIES << ")" << endl;

            if (retry_counter >= MAX_RETRIES) {
                cout << "[Error] Max retries exceeded. Transmission failed." << endl;
                return 1;
            }

            cout << "[Sender] Go-Back-N in action: Rolling back next_seq_num from "
                 << next_seq_num << " back to base " << base << "!" << endl;
            cout << "[Sender] Retransmitting the ENTIRE full window starting from P" << base << "...\n" << endl;

            // Reset next_seq_num back to base so the full window is resent
            next_seq_num = base;
        } else {
            cout << ">>> Batch acknowledged! Window slides forward to base = " << base << ". <<<\n" << endl;
        }
    }

    cout << "==========================================================" << endl;
    cout << "  Success: All " << total_packets << " packets received and acknowledged!" << endl;
    cout << "==========================================================" << endl;

    return 0;
}
