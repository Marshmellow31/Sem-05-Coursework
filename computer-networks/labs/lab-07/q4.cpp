#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Helper function to print window contents
void printWindow(const vector<string>& data, int start, int window_size) {
    int total = data.size();
    cout << "[ ";
    for (int i = start; i < start + window_size && i < total; i++) {
        cout << data[i] << " ";
    }
    cout << "]";
}

// Function representing the Receiver sending a CUMULATIVE ACK
// A cumulative ACK indicates that all packets up to and including 'last_received_seq' have been received.
int receiver(const vector<string>& batch, int last_received_seq, int receiver_window_size) {
    int batch_len = batch.size();
    cout << "  [Receiver] Window size = " << receiver_window_size << endl;
    cout << "  [Receiver] Processing received batch: ";
    for (int i = 0; i < batch_len; i++) {
        cout << batch[i] << " ";
    }
    cout << endl;

    // Cumulative ACK acknowledges all packets up to last_received_seq
    cout << "  [Receiver] Sending Cumulative ACK" << last_received_seq
         << " (Meaning: all packets up to packet index " << last_received_seq << " received safely)" << endl;

    return last_received_seq;
}

// Function representing the Sender
void sender(const vector<string>& data, int sender_window_size, int receiver_window_size) {
    int total_packets = data.size();
    int window_start = 0;

    cout << "=================================================" << endl;
    cout << "  Question 4: Sliding Window with Cumulative ACKs" << endl;
    cout << "  Sender Window Size   : " << sender_window_size << endl;
    cout << "  Receiver Window Size : " << receiver_window_size << endl;
    cout << "  Total Messages       : " << total_packets << endl;
    cout << "=================================================" << endl << endl;

    int round = 1;
    while (window_start < total_packets) {
        cout << "--- ROUND " << round << " ---" << endl;

        // Print window contents BEFORE slide
        cout << "[Sender] Window BEFORE transmission: ";
        printWindow(data, window_start, sender_window_size);
        cout << endl;

        // Prepare the batch to send within current window
        vector<string> batch;
        int last_sent_index = window_start;

        for (int i = window_start; i < window_start + sender_window_size && i < total_packets; i++) {
            cout << "[Sender] Transmitting: " << data[i] << " (index " << i << ")" << endl;
            batch.push_back(data[i]);
            last_sent_index = i;
        }

        cout << endl;

        // Receiver receives batch and returns one cumulative ACK
        int cumulative_ack = receiver(batch, last_sent_index, receiver_window_size);

        cout << endl;
        cout << "[Sender] Received Cumulative ACK" << cumulative_ack << endl;

        // Number of slots to advance is the number of packets acknowledged
        int slots_to_advance = (cumulative_ack - window_start) + 1;
        cout << "[Sender] Sliding window forward by " << slots_to_advance << " slots at once!" << endl;

        cout << "[Sender] Window BEFORE slide: ";
        printWindow(data, window_start, sender_window_size);
        cout << endl;

        // Slide the window forward
        window_start += slots_to_advance;

        // Print window contents AFTER slide
        cout << "[Sender] Window AFTER slide:  ";
        printWindow(data, window_start, sender_window_size);
        cout << endl << endl;

        round++;
    }

    cout << "All packets successfully sent and acknowledged via Cumulative ACKs!" << endl;
}

int main() {
    vector<string> messages = {"A", "B", "C", "D", "E", "F"};
    int sender_window_size = 3;
    int receiver_window_size = 3;

    sender(messages, sender_window_size, receiver_window_size);

    return 0;
}
