//g++ ARQ_Receiver.cpp -o ARQ_Receiver.exe -lws2_32
//.\ARQ_Receiver.exe

//display-   tcp.port == 8080

//wirshark steps
// Follow these steps:
// 1. Open Wireshark.
// 2. Select the Npcap Loopback Adapter.
// 3. Start capturing packets.
// 4. Run the receiver and sender programs.
// 5. Stop capturing after communication finishes.
// 6. Apply this display filter:
// tcp.port == 8080

#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 1);

    cout << "Receiver waiting for sender...\n";

    SOCKET client = accept(server, NULL, NULL);

    int expected = 0;
    int frame;

    while (true) {
        int n = recv(client, (char*)&frame, sizeof(frame), 0);

        if (n <= 0)
            break;

        cout << "Received Frame: " << frame << endl;

        if (frame == expected) {
            cout << "Frame accepted\n";
            expected = 1 - expected;
        }
        else {
            cout << "Duplicate frame discarded\n";
        }

        int ack = expected;
        send(client, (char*)&ack, sizeof(ack), 0);

        cout << "ACK sent: " << ack << endl;
    }

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
