import socket
import time

HOST = "192.168.40.97"
PORT = 4210

def test_echo():
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
        s.settimeout(3)

        print("Connecting...")
        s.connect((HOST, PORT))
        print("Connected")

        for i in range(1, 20000):
            msg = f"HELLO_{i}".encode()

            print(f"-> sending: {msg}")

            s.sendall(msg)

            data = s.recv(1024)

            print(f"<- recived: {data}")

            if data != msg:
                print("❌ ERROR: echo don't work correct!")
                return

        print("✅ Test OK – echo works correct")

if __name__ == "__main__":
    test_echo()
