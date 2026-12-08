//g++ SR_Receiver.cpp -o SR_Receiver.exe -lws2_32
//.\SR_Receiver.exe

//Follow these steps:
// 1. Open Wireshark.
// 2. Select Npcap Loopback Adapter.
// 3. Start capturing packets.
// 4. Run the receiver and sender programs.
// 5. Stop capturing after transmission.
// 6. Apply this display filter:
// tcp.port == 8080

#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

bool sendInt(SOCKET s, int value) {
    return send(s, (char*)&value, sizeof(value), 0)
           == sizeof(value);
}

bool receiveInt(SOCKET s, int &value) {
    return recv(s, (char*)&value, sizeof(value), 0)
           == sizeof(value);
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 1);

    cout << "Receiver waiting...\n";

    SOCKET client = accept(server, NULL, NULL);

    bool frame2Lost = false;
    int frame;

    // Two windows: Frames 0-3 and 4-7
    for (int base = 0; base < 8; base += 4) {

        cout << "\nReceiving window:\n";

        // Receive four frames
        for (int i = 0; i < 4; i++) {

            if (!receiveInt(client, frame))
                return 0;

            cout << "Received Frame: " << frame << endl;

            int ack;

            // Simulate loss of Frame 2 once
            if (frame == 2 && !frame2Lost) {

                cout << "Frame 2 lost!\n";
                cout << "No ACK sent for Frame 2\n";

                frame2Lost = true;
                ack = -1;
            }
            else {

                cout << "Frame accepted and buffered\n";

                ack = frame;

                cout << "ACK sent: " << ack << endl;
            }

            sendInt(client, ack);
        }

        // Receive only the missing frame again
        if (base == 0) {

            if (!receiveInt(client, frame))
                break;

            cout << "\nRetransmitted Frame: "
                 << frame << endl;

            cout << "Frame accepted\n";

            sendInt(client, frame);

            cout << "ACK sent: " << frame << endl;
        }
    }

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
