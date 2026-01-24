import socket

s = socket.socket()
s.connect(("127.0.0.1", 8080))

print("Connected to server")

while True:
    msg = input("Type anything: ")
    s.send(msg.encode())