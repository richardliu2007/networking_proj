import socket
import subprocess
import time
import os

def count_open_fds(pid):
    return len(os.listdir(f"/proc/{pid}/fd"))

server = subprocess.Popen(["./build/server"])
pid = server.pid
clients = []
try:
    time.sleep(0.5)
    baseline = count_open_fds(server.pid)

    # Establish five simultaneous TCP connections.
    for i in range(5):
        client = socket.create_connection(
            ("127.0.0.1", 8080),
            timeout=5
        )
        clients.append(client)

    # Service each connection sequentially.
    for i, client in enumerate(clients):
        payload = f"Message from client {i}".encode()
        client.sendall(payload)

        received = bytearray()

        while len(received) < len(payload):
            chunk = client.recv(len(payload) - len(received))

            if not chunk:
                raise RuntimeError("Premature disconnection")

            received.extend(chunk)

        assert received == payload

        client.close()
        print(f"Client {i} passed")
    time.sleep(1)
    final_count = count_open_fds(server.pid)
    assert final_count == baseline, (
        f"Descriptor count mismatch: "
        f"baseline={baseline}, final={final_count}"
    )

finally:
    for client in clients:
        client.close()
    server.terminate()
    server.wait()