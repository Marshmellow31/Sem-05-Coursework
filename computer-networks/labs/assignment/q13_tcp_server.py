# Q13 - TCP server: receives a message and replies with it in uppercase
import socket

HOST, PORT = "127.0.0.1", 5000

server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)      # TCP
server.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
server.bind((HOST, PORT))
server.listen(1)
print(f"[TCP server] listening on {HOST}:{PORT}")

conn, addr = server.accept()                                     # 3-way handshake done here
print(f"[TCP server] connection accepted from {addr[0]}:{addr[1]}")
message = conn.recv(1024).decode()
reply = message.upper()
print(f"[TCP server] original message : {message}")
print(f"[TCP server] converted message: {reply}")
conn.sendall(reply.encode())
conn.close()
server.close()
print("[TCP server] connection closed")
