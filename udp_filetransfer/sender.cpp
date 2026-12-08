
#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <string>
#include <cstring>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    WSADATA wsa;
    SOCKET clientSocket;
    sockaddr_in serverAddr;

    WSAStartup(MAKEWORD(2, 2), &wsa);

    clientSocket = socket(AF_INET, SOCK_DGRAM, 0);

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);

    string ip;
    cout << "Enter Receiver IP address: ";
    cin >> ip;

    serverAddr.sin_addr.s_addr = inet_addr(ip.c_str());

    string filename;
    cout << "Enter file name: ";
    cin >> filename;

    // Send filename
    sendto(clientSocket, filename.c_str(),
           filename.size() + 1, 0,
           (sockaddr*)&serverAddr, sizeof(serverAddr));

    ifstream file(filename, ios::binary);

    if (!file) {
        cout << "File not found!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    char buffer[BUFFER_SIZE];
    int packetNo = 0;

    while (file) {
        file.read(buffer + sizeof(int),
                  BUFFER_SIZE - sizeof(int));

        int bytesRead = file.gcount();

        if (bytesRead <= 0)
            break;

        memcpy(buffer, &packetNo, sizeof(int));

        int totalSize = sizeof(int) + bytesRead;

        bool acknowledged = false;

        while (!acknowledged) {
            sendto(clientSocket, buffer, totalSize, 0,
                   (sockaddr*)&serverAddr,
                   sizeof(serverAddr));

            // Wait for ACK
            fd_set readfds;
            FD_ZERO(&readfds);
            FD_SET(clientSocket, &readfds);

            timeval timeout;
            timeout.tv_sec = 2;
            timeout.tv_usec = 0;

            int result = select(0, &readfds, NULL,
                                NULL, &timeout);

            if (result > 0) {
                int ack;
                recvfrom(clientSocket, (char*)&ack,
                         sizeof(ack), 0, NULL, NULL);

                if (ack == packetNo)
                    acknowledged = true;
            }
            else {
                cout << "Timeout! Resending packet "
                     << packetNo << endl;
            }
        }

        packetNo++;
    }

    // Send EOF packet
    int endPacket = -1;
    bool done = false;

    while (!done) {
        sendto(clientSocket, (char*)&endPacket,
               sizeof(int), 0,
               (sockaddr*)&serverAddr,
               sizeof(serverAddr));

        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(clientSocket, &readfds);

        timeval timeout;
        timeout.tv_sec = 2;
        timeout.tv_usec = 0;

        if (select(0, &readfds, NULL, NULL,
                   &timeout) > 0) {
            int ack;
            recvfrom(clientSocket, (char*)&ack,
                     sizeof(ack), 0, NULL, NULL);

            if (ack == -1)
                done = true;
        }
    }

    file.close();

    cout << "File transferred successfully!" << endl;

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
