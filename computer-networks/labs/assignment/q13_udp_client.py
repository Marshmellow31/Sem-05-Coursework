# Q13 - UDP client: sends a number and prints the square sent back
import socket

HOST, PORT = "127.0.0.1", 6000
number = 25

client = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)       # UDP
client.settimeout(3)                                             # UDP gives no delivery guarantee
client.sendto(str(number).encode(), (HOST, PORT))                # no connect() needed
print(f"[UDP client] sent number {number}")
data, _ = client.recvfrom(1024)
print(f"[UDP client] square received from server = {data.decode()}")
client.close()
