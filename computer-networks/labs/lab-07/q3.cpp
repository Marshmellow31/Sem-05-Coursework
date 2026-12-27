#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Function representing the Receiver
// In this question with no loss, the receiver simply gets a packet and returns an ACK
string receiver(string packet) {
    cout << "  [Receiver] Received packet: " << packet << endl;
    string ack = "ACK_" + packet;
    cout << "  [Receiver] Sending " << ack << endl;
    return ack;
}

// Function to print the current contents of the sender's window
void printWindow(const vector<string>& data, int start, int window_size) {
    int total = data.size();
    cout << "  Current Window: [ ";
    for (int i = start; i < start + window_size && i < total; i++) {
        cout << data[i] << " ";
    }
    cout << "]" << endl;
}

// Function representing the Sender
void sender(const vector<string>& data, int sender_window_size) {
    int total_packets = data.size();
    int window_start = 0;

    cout << "========================================" << endl;
    cout << "  Sliding Window Protocol (No Loss)" << endl;
    cout << "  Total Packets: " << total_packets << endl;
    cout << "  Sender Window Size: " << sender_window_size << endl;
    cout << "========================================" << endl << endl;

    // Step 1: Send the initial batch of packets up to the window size
    cout << "--- Sending initial batch of packets ---" << endl;
    printWindow(data, window_start, sender_window_size);

    int next_to_send = 0;
    while (next_to_send < sender_window_size && next_to_send < total_packets) {
        cout << "[Sender] Sent packet: " << data[next_to_send] << endl;
        next_to_send++;
    }
    cout << endl;

    // Step 2: As each ACK is received, slide the window and send the next packet
    while (window_start < total_packets) {
        // Simulating receiving the ACK for the packet at window_start
        string current_packet = data[window_start];
        string ack = receiver(current_packet);

        cout << "[Sender] Received: " << ack << " for packet " << current_packet << endl;

        // Slide the window forward by 1 slot
        window_start++;
        cout << ">>> Window slides forward! <<<" << endl;
        printWindow(data, window_start, sender_window_size);

        // If there are still new packets waiting outside the window, send the next one
        if (next_to_send < total_packets) {
            cout << "[Sender] Sending new packet into window: " << data[next_to_send] << endl;
            next_to_send++;
        }
        cout << endl;
    }

    cout << "All packets successfully sent and acknowledged!" << endl;
}

int main() {
    // List of messages as specified in Question 3
    vector<string> messages = {"A", "B", "C", "D", "E", "F"};
    int sender_window_size = 3;

    // Call sender to start the sliding window mechanism
    sender(messages, sender_window_size);

    return 0;
}
