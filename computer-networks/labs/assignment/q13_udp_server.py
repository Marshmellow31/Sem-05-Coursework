# Q13 - UDP server: receives a number and replies with its square
import socket

HOST, PORT = "127.0.0.1", 6000

server = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)       # UDP
server.bind((HOST, PORT))
print(f"[UDP server] waiting for datagrams on {HOST}:{PORT}")

data, addr = server.recvfrom(1024)                               # no accept(), no connection
number = int(data.decode())
square = number * number
print(f"[UDP server] received {number} from {addr[0]}:{addr[1]}")
print(f"[UDP server] sending square = {square}")
server.sendto(str(square).encode(), addr)                        # reply to the sender's address
server.close()
