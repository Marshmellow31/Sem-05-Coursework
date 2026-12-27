# Q13 - TCP client: sends a message and prints the uppercase reply
import socket

HOST, PORT = "127.0.0.1", 5000
message = "hello from computer networks lab"

client = socket.socket(socket.AF_INET, socket.SOCK_STREAM)      # TCP
client.connect((HOST, PORT))                                     # connection setup first
print(f"[TCP client] connected to {HOST}:{PORT}")
client.sendall(message.encode())
reply = client.recv(1024).decode()
print(f"[TCP client] original message : {message}")
print(f"[TCP client] converted message: {reply}")
client.close()
