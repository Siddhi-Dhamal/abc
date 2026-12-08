//g++ GBN_Sender.cpp -o GBN_Sender.exe -lws2_32
//.\GBN_Sender.exe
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

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(s, (sockaddr*)&server,
                sizeof(server)) == SOCKET_ERROR) {
        cout << "Connection failed\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    int windowSize = 4;
    int totalFrames = 8;
    int base = 0;

    while (base < totalFrames) {

        int end = min(base + windowSize, totalFrames);

        cout << "\nSending window:\n";

        // Send all frames in current window
        for (int i = base; i < end; i++) {
            cout << "Sending Frame: " << i << endl;
            sendInt(s, i);
        }

        // Receive cumulative ACKs
        for (int i = base; i < end; i++) {

            int ack;

            if (!receiveInt(s, ack)) {
                cout << "Connection lost\n";
                closesocket(s);
                WSACleanup();
                return 1;
            }

            cout << "ACK received: " << ack << endl;
        }

        base = end;
    }

    cout << "\nAll frames transmitted successfully!\n";

    closesocket(s);
    WSACleanup();

    return 0;
}
