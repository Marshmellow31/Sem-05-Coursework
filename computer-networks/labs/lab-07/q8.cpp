#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

// Helper function to print sender window status
void printSenderWindow(const vector<string>& messages, int base, int window_size, const vector<bool>& acked) {
    int total = messages.size();
    cout << "  Sender Window: [ ";
    for (int i = base; i < base + window_size && i < total; i++) {
        cout << messages[i];
        if (acked[i]) cout << "(ACKed) ";
        else cout << "(Pending) ";
    }
    cout << "]  (base = " << base << ")" << endl;
}

// Helper to print receiver buffer status
void printReceiverBuffer(const vector<string>& messages, int rcv_base, int rcv_window_size, const vector<bool>& rcv_buffered) {
    int total = messages.size();
    cout << "  Receiver Buffer: [ ";
    for (int i = rcv_base; i < rcv_base + rcv_window_size && i < total; i++) {
        cout << messages[i];
        if (rcv_buffered[i]) cout << "(Buffered) ";
        else cout << "(Empty) ";
    }
    cout << "]  (expecting in-order: " << messages[rcv_base] << ")" << endl;
}

int main() {
    vector<string> messages = {"P0", "P1", "P2", "P3", "P4", "P5"};
    int total = messages.size();
    int sender_window_size = 4;
    int receiver_window_size = 4;
    double loss_prob = 0.3; // 30% loss probability

    srand(time(0));

    int base = 0;
    int next_seq = 0;

    // Sender state
    vector<bool> acked(total, false);
    vector<int> retry_counts(total, 0);
    const int MAX_RETRIES = 5;

    // Receiver state
    vector<bool> rcv_buffered(total, false);
    int rcv_base = 0; // The lowest expected in-order packet for application delivery

    cout << "================================================================" << endl;
    cout << "  Question 8: Selective Repeat with Loss & Selective Retransmission" << endl;
    cout << "  Sender Window Size   : " << sender_window_size << endl;
    cout << "  Receiver Window Size : " << receiver_window_size << endl;
    cout << "  Total Packets        : " << total << endl;
    cout << "  Simulated Loss Rate  : " << (loss_prob * 100) << "%" << endl;
    cout << "================================================================" << endl << endl;

    // Simulate loss clearly: e.g. on first transmission, drop P1 to show selective repeat behavior clearly
    bool dropped_p1_once = false;

    while (base < total) {
        cout << "========================================================" << endl;
        cout << "--- CURRENT CYCLE (Sender Base = " << base << ") ---" << endl;
        printSenderWindow(messages, base, sender_window_size, acked);
        printReceiverBuffer(messages, rcv_base, receiver_window_size, rcv_buffered);
        cout << endl;

        // Step 1: Send any packets in window that have not yet been sent
        vector<int> packets_to_transmit;

        // First check if any packet has timed out and needs selective retransmission
        for (int i = base; i < base + sender_window_size && i < total; i++) {
            if (!acked[i] && i < next_seq) {
                // This packet was sent before, but not ACKed yet -> per-packet timer expired!
                retry_counts[i]++;
                if (retry_counts[i] > MAX_RETRIES) {
                    cout << "[Error] Exceeded max retries for packet " << messages[i] << endl;
                    return 1;
                }
                cout << "[Sender] [TIMEOUT] Per-packet timer expired for " << messages[i] << "!" << endl;
                cout << "[Sender] Selective Retransmission: Resending ONLY " << messages[i]
                     << " (Retry #" << retry_counts[i] << ")" << endl;
                packets_to_transmit.push_back(i);
            }
        }

        // Send newly available packets within window
        while (next_seq < base + sender_window_size && next_seq < total) {
            cout << "[Sender] First transmission of: " << messages[next_seq] << endl;
            packets_to_transmit.push_back(next_seq);
            next_seq++;
        }
        cout << endl;

        // Step 2: Channel and Receiver Processing
        int num_tx = packets_to_transmit.size();
        for (int i = 0; i < num_tx; i++) {
            int pkt_idx = packets_to_transmit[i];
            string pkt_name = messages[pkt_idx];

            // Simulate packet drop:
            // For clear demonstration, drop P1 on its first attempt, and use loss_prob for others
            bool drop_this = false;
            if (pkt_name == "P1" && !dropped_p1_once) {
                drop_this = true;
                dropped_p1_once = true;
            } else if (retry_counts[pkt_idx] == 0 && ((double)rand() / RAND_MAX < loss_prob)) {
                drop_this = true;
            }

            if (drop_this) {
                cout << "  *** [CHANNEL LOSS] " << pkt_name << " was DROPPED in the network! ***" << endl;
                continue; // Packet is lost, does not reach receiver
            }

            // Packet reaches receiver!
            cout << "  [Receiver] Packet " << pkt_name << " arrived safely." << endl;

            if (pkt_idx >= rcv_base && pkt_idx < rcv_base + receiver_window_size) {
                // Buffer the packet
                rcv_buffered[pkt_idx] = true;

                if (pkt_idx == rcv_base) {
                    cout << "  [Receiver] " << pkt_name << " is IN-ORDER! Stored in buffer." << endl;
                } else {
                    cout << "  [Receiver] " << pkt_name << " is OUT-OF-ORDER (waiting for "
                         << messages[rcv_base] << ") -> BUFFERED! (NOT discarded like Go-Back-N)" << endl;
                }

                // Send individual ACK
                cout << "  [Receiver] Sending Individual ACK for " << pkt_name << endl;

                // Sender receives the individual ACK
                acked[pkt_idx] = true;
                cout << "  [Sender] Received Individual ACK for " << pkt_name
                     << " -> Marked as ACKED." << endl;
            }
        }

        cout << endl;

        // Step 3: Receiver delivers in-order buffered packets to application
        cout << "[Receiver Check] Delivering consecutive buffered packets to upper layer:" << endl;
        bool delivered_any = false;
        while (rcv_base < total && rcv_buffered[rcv_base]) {
            cout << "  -> Delivered packet " << messages[rcv_base] << " to Application!" << endl;
            rcv_base++;
            delivered_any = true;
        }
        if (!delivered_any) {
            cout << "  -> (None delivered: still waiting for missing in-order packet "
                 << messages[rcv_base] << ")" << endl;
        }
        cout << endl;

        // Step 4: Sender slides window forward over consecutive acknowledged packets
        int old_base = base;
        while (base < total && acked[base]) {
            base++;
        }

        if (base > old_base) {
            cout << ">>> [Sender Window Slide] Base advanced from " << old_base
                 << " to " << base << " (slid by " << (base - old_base) << " slots)! <<<\n" << endl;
        } else {
            cout << ">>> [Sender Window Stalled] Base remains at " << base
                 << " waiting for missing ACK. Cannot slide yet. <<<\n" << endl;
        }
    }

    cout << "================================================================" << endl;
    cout << "  All packets successfully delivered in order via Selective Repeat!" << endl;
    cout << "================================================================" << endl;

    return 0;
}
