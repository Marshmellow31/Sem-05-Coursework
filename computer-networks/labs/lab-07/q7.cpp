#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Helper function to print sender window
void printSenderWindow(const vector<string>& messages, int base, int window_size, const vector<bool>& acked) {
    int total = messages.size();
    cout << "  Sender Window: [ ";
    for (int i = base; i < base + window_size && i < total; i++) {
        cout << messages[i];
        if (acked[i]) cout << "(ACKed) ";
        else cout << "(Sent) ";
    }
    cout << "]  (base = " << base << ")" << endl;
}

// Receiver function for Selective Repeat:
// Receives packet, stores in receiver buffer, and sends an INDIVIDUAL ACK
string receiver(int pkt_idx, const string& pkt_name, vector<bool>& rcv_buffer) {
    cout << "  [Receiver] Received: " << pkt_name << endl;

    // Buffer the packet
    rcv_buffer[pkt_idx] = true;
    cout << "  [Receiver] Buffered " << pkt_name << " in receive buffer." << endl;

    // Send individual ACK for this specific packet
    string ack = "ACK_" + pkt_name;
    cout << "  [Receiver] Sending individual ACK: " << ack << endl;
    return ack;
}

void selectiveRepeatNoLoss(const vector<string>& messages, int sender_window_size, int receiver_window_size) {
    int total = messages.size();
    int base = 0;
    int next_seq = 0;

    // Track which packets have been acknowledged at sender
    vector<bool> acked(total, false);

    // Track receiver's buffer
    vector<bool> rcv_buffer(total, false);

    cout << "=======================================================" << endl;
    cout << "  Question 7: Basic Selective Repeat (No Loss)" << endl;
    cout << "  Sender Window Size   : " << sender_window_size << endl;
    cout << "  Receiver Window Size : " << receiver_window_size << endl;
    cout << "  Total Messages       : " << total << endl;
    cout << "=======================================================" << endl << endl;

    while (base < total) {
        cout << "--- Current State ---" << endl;
        printSenderWindow(messages, base, sender_window_size, acked);

        // Step 1: Send all new packets within sender window
        vector<int> sent_in_this_step;
        while (next_seq < base + sender_window_size && next_seq < total) {
            cout << "[Sender] Transmitting: " << messages[next_seq] << endl;
            sent_in_this_step.push_back(next_seq);
            next_seq++;
        }
        cout << endl;

        // Step 2: Receiver receives each packet and sends individual ACKs
        int sent_count = sent_in_this_step.size();
        for (int i = 0; i < sent_count; i++) {
            int pkt_idx = sent_in_this_step[i];
            string ack = receiver(pkt_idx, messages[pkt_idx], rcv_buffer);

            // Step 3: Sender processes individual ACK
            acked[pkt_idx] = true;
            cout << "[Sender] Received individual ACK: " << ack
                 << " -> Marked " << messages[pkt_idx] << " as ACKED." << endl;

            // In Selective Repeat, sender window slides only if the base packet has been acknowledged!
            int old_base = base;
            while (base < total && acked[base]) {
                base++;
            }

            if (base > old_base) {
                cout << ">>> Base packet was acknowledged! Sender window slides forward by "
                     << (base - old_base) << " slot(s) to base " << base << ". <<<\n";
            } else {
                cout << ">>> Packet acknowledged, but base (" << messages[base]
                     << ") is not yet acknowledged. Window does NOT slide yet. <<<\n";
            }

            printSenderWindow(messages, base, sender_window_size, acked);
            cout << endl;
        }
    }

    cout << "All packets successfully sent, individually acknowledged, and delivered!" << endl;
}

int main() {
    // Messages specified in Question 7
    vector<string> messages = {"P0", "P1", "P2", "P3", "P4", "P5"};
    int sender_window_size = 4;
    int receiver_window_size = 4;

    selectiveRepeatNoLoss(messages, sender_window_size, receiver_window_size);

    return 0;
}
