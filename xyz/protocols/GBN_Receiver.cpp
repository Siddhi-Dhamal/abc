//g++ GBN_Receiver.cpp -o GBN_Receiver.exe -lws2_32
//.\GBN_Receiver.exe
#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

bool receiveInt(SOCKET s, int &value) {
    char *p = (char*)&value;
    int received = 0;

    while (received < sizeof(int)) {
        int n = recv(s, p + received,
                     sizeof(int) - received, 0);
        if (n <= 0) return false;
        received += n;
    }
    return true;
}

bool sendInt(SOCKET s, int value) {
    char *p = (char*)&value;
    int sent = 0;

    while (sent < sizeof(int)) {
        int n = send(s, p + sent,
                     sizeof(int) - sent, 0);
        if (n <= 0) return false;
        sent += n;
    }
    return true;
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

    int expected = 0;
    int frame;

    while (receiveInt(client, frame)) {

        cout << "Received Frame: " << frame << endl;

        if (frame == expected) {
            cout << "Frame accepted\n";
            expected++;
        }
        else {
            cout << "Frame rejected (Out of order)\n";
        }

        // Cumulative ACK: next expected frame
        int ack = expected;

        sendInt(client, ack);

        cout << "ACK sent: " << ack << endl;
    }

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
