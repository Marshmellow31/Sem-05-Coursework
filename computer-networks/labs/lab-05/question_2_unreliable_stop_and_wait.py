# Computer Networks Lab 05 - Question 2
# Stop-and-Wait protocol with packet/ACK loss and retries

import random


LOSS_CHANCE = 0.3       # 30% chance that a packet or ACK is lost
MAX_ATTEMPTS = 5        # Maximum times a sender can try one packet


def receiver(packet):
    """Try to receive a packet. Return ACK if it arrives successfully."""
    if random.random() < LOSS_CHANCE:
        print("Channel: Packet was lost")
        return None

    print("Receiver: Packet received ->", packet)

    if random.random() < LOSS_CHANCE:
        print("Channel: ACK was lost")
        return None

    print("Receiver: Sending ACK")
    return "ACK"


def sender(messages):
    """Send each packet again when its ACK is not received."""
    for packet_number, message in enumerate(messages, start=1):
        acknowledged = False

        for attempt in range(1, MAX_ATTEMPTS + 1):
            print("\nSender: Sending packet", packet_number,
                  "(attempt", attempt, ")->", message)

            ack = receiver(message)

            if ack == "ACK":
                print("Sender: ACK received")
                print("Packet", packet_number, "took", attempt, "attempt(s)")
                acknowledged = True
                break

            print("Sender: Timeout - ACK not received. Resending packet...")

        if not acknowledged:
            print("\nFailure: Packet", packet_number,
                  "was not acknowledged after", MAX_ATTEMPTS, "attempts.")
            return

    print("\nSuccess: All packets were sent and acknowledged.")


messages = ["Hello", "World", "CS", "Network"]
sender(messages)
