
#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    WSADATA wsa;
    SOCKET serverSocket;
    sockaddr_in serverAddr, clientAddr;
    int clientLen = sizeof(clientAddr);

    WSAStartup(MAKEWORD(2, 2), &wsa);

    serverSocket = socket(AF_INET, SOCK_DGRAM, 0);

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddr,
         sizeof(serverAddr));

    cout << "UDP Receiver started..." << endl;

    char buffer[BUFFER_SIZE];
    string filename;

    // Receive filename
    int n = recvfrom(serverSocket, buffer,
                     BUFFER_SIZE, 0,
                     (sockaddr*)&clientAddr, &clientLen);

    buffer[n] = '\0';
    filename = buffer;

    cout << "Receiving file: " << filename << endl;

    ofstream file("received_" + filename,
                  ios::binary);

    int expectedPacket = 0;

    while (true) {
        int bytes = recvfrom(serverSocket, buffer,
                             BUFFER_SIZE, 0,
                             (sockaddr*)&clientAddr,
                             &clientLen);

        if (bytes <= 0)
            continue;

        int packetNo;
        memcpy(&packetNo, buffer, sizeof(int));

        int packetSize = bytes - sizeof(int);

        // End of file
        if (packetNo == -1) {
            sendto(serverSocket, (char*)&packetNo,
                   sizeof(int), 0,
                   (sockaddr*)&clientAddr, clientLen);
            break;
        }

        if (packetNo == expectedPacket) {
            file.write(buffer + sizeof(int), packetSize);
            expectedPacket++;
        }

        // Send ACK
        sendto(serverSocket,
               (char*)&packetNo, sizeof(int), 0,
               (sockaddr*)&clientAddr, clientLen);
    }

    file.close();

    cout << "File received successfully!" << endl;

    closesocket(serverSocket);
    WSACleanup();

    return 0;
}


//g++ receiver.cpp -o receiver.exe -lws2_32
//.\receiver.exe
//g++ sender.cpp -o sender.exe -lws2_32

//Enter Receiver IP address: 127.0.0.1
//Enter file name: sample.txt

