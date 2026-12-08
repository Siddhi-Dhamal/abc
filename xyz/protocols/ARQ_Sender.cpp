
#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&server, sizeof(server));

    int seq = 0;
    int ack;

    for (int i = 1; i <= 5; i++) {

        cout << "\nSending Frame: " << seq << endl;

        send(s, (char*)&seq, sizeof(seq), 0);

        recv(s, (char*)&ack, sizeof(ack), 0);

        cout << "ACK received: " << ack << endl;

        if (ack == 1 - seq) {
            cout << "Frame successfully transmitted\n";
            seq = 1 - seq;
        }
        else {
            cout << "ACK not received correctly\n";
            i--;
        }
    }

    closesocket(s);
    WSACleanup();

    return 0;
}
