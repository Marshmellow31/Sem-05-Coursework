# Computer Networks Lab 05 - Question 1
# Simple Stop-and-Wait protocol simulation


def receiver(packet):
    """Receive one packet and send an ACK back."""
    print("Receiver: Packet received ->", packet)
    ack = "ACK"
    print("Receiver: Sending", ack)
    return ack


def sender(messages):
    """Send one packet, wait for its ACK, then send the next packet."""
    for packet_number, message in enumerate(messages, start=1):
        print("\nSender: Sending packet", packet_number, "->", message)

        # The function call represents sending the packet through a channel.
        ack = receiver(message)

        print("Sender:", ack, "received for packet", packet_number)
        print("Sender: Moving to the next packet")


messages = ["Hello", "World", "CS", "Network"]
sender(messages)
