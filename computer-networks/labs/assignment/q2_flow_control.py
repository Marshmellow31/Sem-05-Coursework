# Computer Networks Assignment - Question 2
# Stop-and-Wait, Sliding Window, Cumulative ACK and Go-Back-N simulations
# Run:  python3 q2_flow_control.py a     (or b, c, d, e, f, all)

import random
import sys

SEED = 7          # fixed seed so the lossy runs are reproducible


# =============================================================== Q2(a)
def q2a():
    print("Q2(a) Basic Stop-and-Wait (sender window = 1, receiver window = 1)\n")
    channel = []                          # in-memory channel

    def receiver():
        packet = channel.pop(0)
        print(f"   Receiver : got packet {packet[0]} '{packet[1]}'")
        channel.append(("ACK", packet[0]))
        print(f"   Receiver : sent ACK{packet[0]}")

    def sender(data):
        for seq, msg in enumerate(data):
            print(f"Sender   : sending packet {seq} '{msg}'  -> waiting for ACK")
            channel.append((seq, msg))
            receiver()
            ack = channel.pop(0)
            print(f"Sender   : ACK{ack[1]} received -> move to next packet\n")
        print("All packets delivered.")

    sender(["Hello", "MCA", "CS", "Network"])


# =============================================================== Q2(b)
def q2b():
    random.seed(SEED)
    LOSS, TIMEOUT, MAX_RETRIES = 0.3, 3, 5
    print("Q2(b) Stop-and-Wait with timeout and retransmission")
    print(f"      loss probability = {LOSS}, timeout = {TIMEOUT} ticks, max retries = {MAX_RETRIES}\n")

    def receiver(packet):
        if random.random() < LOSS:
            print("      Channel : PACKET LOST")
            return None
        print(f"      Receiver: got packet {packet[0]} '{packet[1]}', sending ACK{packet[0]}")
        if random.random() < LOSS:
            print(f"      Channel : ACK{packet[0]} LOST")
            return None
        return f"ACK{packet[0]}"

    def sender(data):
        summary = []
        for seq, msg in enumerate(data):
            attempts = 0
            while True:
                attempts += 1
                if attempts > MAX_RETRIES:
                    print(f"   FAILURE: packet {seq} gave up after {MAX_RETRIES} retries\n")
                    summary.append((msg, "FAILED"))
                    break
                print(f"   Sender  : packet {seq} '{msg}' (attempt {attempts})")
                ack = receiver((seq, msg))
                if ack:
                    print(f"   Sender  : {ack} received\n")
                    summary.append((msg, attempts))
                    break
                for tick in range(1, TIMEOUT + 1):         # counter instead of sleep
                    pass
                print(f"   Sender  : timer reached {TIMEOUT} ticks -> TIMEOUT, resending")
        print("Summary of attempts:")
        for msg, n in summary:
            print(f"   {msg:<8} -> {n} attempt(s)" if n != "FAILED" else f"   {msg:<8} -> FAILED")

    sender(["Hello", "MCA", "CS", "Network"])


# =============================================================== Q2(c)
def window_str(data, base, size):
    return "[" + " ".join(data[base:base + size]) + "]"


def q2c():
    data = ["A", "B", "C", "D", "E", "F"]
    sws = 3
    print("Q2(c) Basic sliding window (no loss)")
    print(f"      sender window = {sws}, receiver window = {sws}\n")
    channel = []

    def receiver(rws):
        acks = []
        while channel:
            seq, msg = channel.pop(0)
            print(f"   Receiver : got {msg} (seq {seq}) -> ACK{seq}")
            acks.append(seq)
        return acks

    def sender(data, sender_window_size):
        base, nxt, batch = 0, 0, 1
        while base < len(data):
            sent = []
            while nxt < base + sender_window_size and nxt < len(data):
                channel.append((nxt, data[nxt]))
                sent.append(data[nxt])
                nxt += 1
            print(f"Batch {batch}: window {window_str(data, base, sender_window_size)}"
                  f"  sending {', '.join(sent)}")
            for ack in receiver(sender_window_size):
                base = ack + 1
                print(f"   Sender   : ACK{ack} received, window slides -> "
                      f"{window_str(data, base, sender_window_size) if base < len(data) else '[ ] (done)'}")
            batch += 1
            print()
        print("All packets acknowledged.")

    sender(data, sws)


# =============================================================== Q2(d)
def q2d():
    data = ["A", "B", "C", "D", "E", "F", "G", "H"]
    sws, rws = 4, 3
    print("Q2(d) Sliding window with cumulative ACKs")
    print(f"      sender_window_size   = {sws}")
    print(f"      receiver_window_size = {rws}   (can differ from the sender's)\n")

    def seqs(base, size):
        return "[" + " ".join(str(s) for s in range(base, min(base + size, len(data)))) + "]"

    expected = 0

    def receiver(packets):
        nonlocal expected
        accepted = 0
        for seq, msg in packets:
            if seq == expected and accepted < rws:
                expected += 1
                accepted += 1
                print(f"   Receiver : accepted seq {seq} ({msg})")
            else:
                print(f"   Receiver : seq {seq} ({msg}) not accepted now (buffer full)")
        print(f"   Receiver : sends cumulative ACK{expected - 1}")
        return expected - 1

    base, nxt, rnd = 0, 0, 1
    while base < len(data):
        packets = []
        while nxt < base + sws and nxt < len(data):
            packets.append((nxt, data[nxt]))
            nxt += 1
        print(f"Round {rnd}: sender window BEFORE = seqs {seqs(base, sws)}"
              f"  sending {[p[0] for p in packets]}")
        ack = receiver(packets)
        slide = ack + 1 - base
        base = ack + 1
        nxt = base                           # unaccepted ones are sent again
        print(f"   Sender   : ACK{ack} -> slide by {slide} slot(s) at once")
        print(f"   Sender window AFTER  = seqs {seqs(base, sws) if base < len(data) else '[ ] (done)'}\n")
        rnd += 1
    print("All packets acknowledged.")


# =============================================================== Q2(e)
def q2e():
    n = 8
    sws, rws = 4, 1
    print("Q2(e) Basic Go-Back-N (no loss)")
    print(f"      sender_window_size   = {sws}")
    print(f"      receiver_window_size = {rws}  (GBN receiver accepts only the next in-order")
    print("                              packet and never buffers, so its window is 1)\n")
    base = next_seq = expected = 0
    while base < n:
        print(f"base = {base}, next_seq_num = {next_seq}  window = "
              f"[{', '.join('P' + str(i) for i in range(base, min(base + sws, n)))}]")
        while next_seq < base + sws and next_seq < n:
            print(f"   Sender   : send P{next_seq}")
            next_seq += 1
        print(f"   in flight : {next_seq - base} packet(s), base = {base}, next_seq_num = {next_seq}")
        last_ack = None
        for seq in range(base, next_seq):
            if seq == expected:
                expected += 1
                last_ack = seq
                print(f"   Receiver : P{seq} in order -> deliver, ACK{seq}")
        base = last_ack + 1
        print(f"   Sender   : cumulative ACK{last_ack} -> base slides to {base}\n")
    print("All packets delivered in order.")


# =============================================================== Q2(f)
def q2f():
    random.seed(SEED)
    n, sws, rws, loss_prob, MAX_RETRIES = 8, 4, 1, 0.25, 10
    print("Q2(f) Go-Back-N with loss and retransmission")
    print(f"      sender_window_size = {sws}, receiver_window_size = {rws}, loss_prob = {loss_prob}\n")
    base = expected = 0
    timeouts = 0
    retransmit = False
    while base < n:
        end = min(base + sws, n)
        window = ", ".join("P" + str(i) for i in range(base, end))
        if retransmit:
            print(f"RETRANSMIT (timeout #{timeouts}): go back to P{base}, resend whole window [{window}]")
        else:
            print(f"SEND window [{window}]")
        print(f"   sender_window_size = {sws}, receiver_window_size = {rws}")
        for seq in range(base, end):
            if random.random() < loss_prob:
                print(f"   Channel  : P{seq} DROPPED")
                continue
            if seq == expected:
                expected += 1
                print(f"   Receiver : P{seq} accepted in order -> ACK{seq}")
            else:
                print(f"   Receiver : P{seq} DISCARDED (out of order, expected P{expected})"
                      f" -> re-send ACK{expected - 1}")
        new_base = expected
        if new_base > base:
            print(f"   Sender   : cumulative ACK{new_base - 1} -> base slides {base} -> {new_base}")
        if new_base < end:                   # something in this window was not ACKed
            timeouts += 1
            print(f"   Sender   : timer expired, no ACK for P{new_base}  [retry counter = {timeouts}]\n")
            if timeouts > MAX_RETRIES:
                print("Too many timeouts, giving up.")
                return
            retransmit = True
        else:
            print()
            retransmit = False
        base = new_base
    print(f"All {n} packets delivered in order. Total timeout events = {timeouts}")


parts = {"a": q2a, "b": q2b, "c": q2c, "d": q2d, "e": q2e, "f": q2f}
choice = sys.argv[1] if len(sys.argv) > 1 else "all"
for key in (parts if choice == "all" else [choice]):
    parts[key]()
    print()
