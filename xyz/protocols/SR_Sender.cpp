//g++ SR_Sender.cpp -o SR_Sender.exe -lws2_32
//.\SR_Sender.exe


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

    for (int base = 0; base < totalFrames;
         base += windowSize) {

        cout << "\nSending window:\n";

        bool acked[4] = {false, false, false, false};

        // Send all frames in the window
        for (int i = 0; i < windowSize; i++) {

            int frame = base + i;

            cout << "Sending Frame: " << frame << endl;

            sendInt(s, frame);
        }

        // Receive individual ACKs
        for (int i = 0; i < windowSize; i++) {

            int ack;

            if (!receiveInt(s, ack)) {
                cout << "Connection lost\n";
                closesocket(s);
                WSACleanup();
                return 1;
            }

            if (ack == -1) {
                cout << "ACK missing for Frame "
                     << base + i << endl;
            }
            else {
                cout << "ACK received for Frame "
                     << ack << endl;

                acked[i] = true;
            }
        }

        // Retransmit only unacknowledged frames
        for (int i = 0; i < windowSize; i++) {

            if (!acked[i]) {

                int frame = base + i;

                cout << "\nRetransmitting Frame: "
                     << frame << endl;

                sendInt(s, frame);

                int ack;

                if (!receiveInt(s, ack) || ack != frame) {
                    cout << "Retransmission failed\n";
                    closesocket(s);
                    WSACleanup();
                    return 1;
                }

                cout << "ACK received for Frame "
                     << ack << endl;
            }
        }
    }

    cout << "\nAll frames transmitted successfully!\n";

    closesocket(s);
    WSACleanup();

    return 0;
}
