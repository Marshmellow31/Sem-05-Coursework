# Computer Networks Assignment - Question 3 (also used for Q9, Q10, Q19)
# (a) VLSM subnetting  (b) IPv4 header checksum  (c) IP fragmentation

import ipaddress
import sys


# ================================================================ (a) VLSM
def prefix_for(hosts):
    """Smallest prefix whose block holds hosts + network + broadcast."""
    size = 1
    while size < hosts + 2:
        size *= 2
    return 32 - (size.bit_length() - 1), size


def vlsm(block, needs, detailed=False):
    net = ipaddress.ip_network(block)
    start = int(net.network_address)
    rows = []
    for name, hosts in sorted(needs, key=lambda x: -x[1]):      # largest first
        prefix, size = prefix_for(hosts)
        sub = ipaddress.ip_network(f"{ipaddress.ip_address(start)}/{prefix}")
        if sub.broadcast_address > net.broadcast_address:
            raise ValueError("block too small")
        rows.append((name, hosts, sub))
        start += size
    if detailed:
        print(f"{'Network':<12}{'Need':>5}{'Block':>7}  {'Subnet':<18}{'Mask':<17}"
              f"{'First host':<16}{'Last host':<16}{'Broadcast':<16}")
        for name, hosts, s in rows:
            h = list(s.hosts())
            print(f"{name:<12}{hosts:>5}{s.num_addresses:>7}  {str(s):<18}{str(s.netmask):<17}"
                  f"{str(h[0]):<16}{str(h[-1]):<16}{str(s.broadcast_address):<16}")
    else:
        for name, hosts, s in rows:
            print(f"{name} {s}")
    used = sum(s.num_addresses for _, _, s in rows)
    print(f"\nAddresses used: {used} of {net.num_addresses}, free from "
          f"{ipaddress.ip_address(start)} onward")
    return rows


# ============================================================ (b) checksum
def to_bytes(hexstr):
    return bytes(int(x, 16) for x in hexstr.split())


def ones_sum(data):
    total = 0
    for i in range(0, len(data), 2):
        total += (data[i] << 8) | data[i + 1]
        total = (total & 0xFFFF) + (total >> 16)
    return total


def compute_checksum(header):
    h = bytearray(header)
    h[10] = h[11] = 0                         # checksum bytes 11 and 12 set to 00 00
    return (~ones_sum(h)) & 0xFFFF


def verify_checksum(header):
    return "VALID" if ones_sum(header) == 0xFFFF else "DROP"


HEADERS = {
    "H0": "45 00 00 3C 1C 46 40 00 40 06 00 00 AC 10 0A 63 AC 10 0A 0C",
    "H1": "45 00 00 3C 1C 46 40 00 40 06 B1 E6 AC 10 0A 63 AC 10 0A 0C",
    "H2": "45 00 00 3C 1C 46 40 00 41 06 B1 E6 AC 10 0A 63 AC 10 0A 0C",
    "H3": "45 00 00 3C 1C 46 40 00 40 06 B1 E6 AC 10 0A 62 AC 10 0A 0C",
}


def part_b():
    h0 = to_bytes(HEADERS["H0"])
    print("16-bit words of H0:", " ".join(f"{h0[i]:02X}{h0[i+1]:02X}" for i in range(0, 20, 2)))
    total = sum((h0[i] << 8) | h0[i + 1] for i in range(0, 20, 2))
    print(f"Raw sum = 0x{total:X}, after wrap = 0x{ones_sum(h0):04X}")
    print(f"compute_checksum(H0) = 0x{compute_checksum(h0):04X}\n")
    notes = {"H1": "unchanged header",
             "H2": "byte 9 (TTL) is 41 instead of 40",
             "H3": "byte 16 (source IP) is 62 instead of 63"}
    for name in ("H1", "H2", "H3"):
        h = to_bytes(HEADERS[name])
        print(f"verify_checksum({name}) = {verify_checksum(h):<5}  "
              f"(sum = 0x{ones_sum(h):04X}; {notes[name]})")


# ========================================================= (c) fragmentation
def fragment(total_size, mtu, header=20, start_offset=0, last_mf=0, label="Fragment", quiet=False):
    data = total_size - header
    per = (mtu - header) // 8 * 8                # data per fragment, multiple of 8
    frags, sent = [], 0
    while sent < data:
        size = min(per, data - sent)
        more = 1 if sent + size < data else last_mf
        frags.append((size, start_offset + sent // 8, more))
        sent += size
    if not quiet:
        print(f"Total = {total_size} B, data = {data} B, MTU = {mtu} B, "
              f"max data per fragment = {per} B -> {len(frags)} fragments")
        for i, (size, off, mf) in enumerate(frags, 1):
            print(f"{label} {i} -> data = {size}, offset = {off}, MF = {mf}"
                  f"   (total length = {size + header})")
    return frags


def two_routers(total, mtu1, mtu2):
    print(f"Router 1 (MTU {mtu1})")
    f1 = fragment(total, mtu1)
    print(f"\nRouter 2 (MTU {mtu2}) - each fragment from router 1 is split again")
    count = 0
    for i, (size, off, mf) in enumerate(f1, 1):
        if size + 20 <= mtu2:
            count += 1
            print(f"  F{i} fits -> data = {size}, offset = {off}, MF = {mf}")
            continue
        sub = fragment(size + 20, mtu2, start_offset=off, last_mf=mf, quiet=True)
        for j, (s, o, m) in enumerate(sub, 1):
            count += 1
            print(f"  F{i}.{j} -> data = {s}, offset = {o}, MF = {m}")
    print(f"Fragments arriving at destination: {count}")


if __name__ == "__main__":
    part = sys.argv[1] if len(sys.argv) > 1 else "all"
    if part in ("a", "all"):
        print("Q3(a) VLSM for 192.168.1.0/24\n")
        vlsm("192.168.1.0/24", [("Staff", 50), ("Lab", 20), ("Servers", 10), ("Router link", 2)])
        print()
        vlsm("192.168.1.0/24", [("Staff", 50), ("Lab", 20), ("Servers", 10), ("Router link", 2)],
             detailed=True)
        print()
    if part in ("b", "all"):
        print("Q3(b) IPv4 header checksum\n")
        part_b()
        print()
    if part in ("c", "all"):
        print("Q3(c) Case A (first link)")
        fragment(4000, 1500)
        print("\nQ3(c) Case B (second link)")
        fragment(3000, 1000)
        print()
    if part == "q9":
        print("Q9 VLSM for 192.168.10.0/24\n")
        vlsm("192.168.10.0/24", [("HR", 25), ("Sales", 50), ("Engineering", 100), ("Management", 10)],
             detailed=True)
    if part == "q10":
        print("Q10 4500-byte packet, MTU 1500\n")
        fragment(4500, 1500)
    if part == "q19":
        print("Q19 4800-byte datagram, MTU 1400 then MTU 600\n")
        two_routers(4800, 1400, 600)
