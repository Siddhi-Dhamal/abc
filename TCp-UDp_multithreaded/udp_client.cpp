//g++ udp_client.cpp -o udp_client.exe -std=c++11 -lws2_32
//.\udp_client.exe
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <string>
using namespace std;

SOCKET clientSocket;
sockaddr_in serverAddr;

DWORD WINAPI receiveMessages(LPVOID arg) {
    char buffer[1024];
    sockaddr_in from;
    int fromLen = sizeof(from);

    while (true) {
        int n = recvfrom(clientSocket, buffer, sizeof(buffer) - 1, 0,
                         (sockaddr*)&from, &fromLen);

        if (n == SOCKET_ERROR)
            break;

        buffer[n] = '\0';
        cout << "\n" << buffer << endl;
        cout << "You: ";
        cout.flush();
    }

    return 0;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    clientSocket = socket(AF_INET, SOCK_DGRAM, 0);

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(9090);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    sendto(clientSocket, "JOIN", 4, 0,
           (sockaddr*)&serverAddr, sizeof(serverAddr));

    cout << "Connected to UDP Chat Server!" << endl;

    // Separate thread receives messages
    HANDLE thread = CreateThread(
        NULL, 0, receiveMessages, NULL, 0, NULL
    );

    string msg;

    while (true) {
        cout << "You: ";
        getline(cin, msg);

        if (msg == "exit") {
            sendto(clientSocket, "LEAVE", 5, 0,
                   (sockaddr*)&serverAddr, sizeof(serverAddr));
            break;
        }

        string fullMsg = "Client: " + msg;

        sendto(clientSocket, fullMsg.c_str(),
               (int)fullMsg.length(), 0,
               (sockaddr*)&serverAddr, sizeof(serverAddr));
    }

    closesocket(clientSocket);
    WaitForSingleObject(thread, 1000);
    CloseHandle(thread);

    WSACleanup();
    return 0;
}
