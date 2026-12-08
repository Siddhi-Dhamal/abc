//g++ udp_server.cpp -o udp_server.exe -std=c++11 -lws2_32
//.\udp_server.exe
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <vector>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

struct Client {
    sockaddr_in address;
};

vector<Client> clients;
CRITICAL_SECTION cs;

DWORD WINAPI receiveMessages(LPVOID arg) {
    SOCKET server = *(SOCKET*)arg;
    char buffer[1024];
    sockaddr_in clientAddr;
    int addrLen = sizeof(clientAddr);

    while (true) {
        int n = recvfrom(server, buffer, sizeof(buffer) - 1, 0,
                         (sockaddr*)&clientAddr, &addrLen);

        if (n == SOCKET_ERROR)
            continue;

        buffer[n] = '\0';
        string msg(buffer);

        if (msg == "JOIN") {
            EnterCriticalSection(&cs);

            bool found = false;
            for (auto &c : clients) {
                if (c.address.sin_addr.s_addr == clientAddr.sin_addr.s_addr &&
                    c.address.sin_port == clientAddr.sin_port) {
                    found = true;
                    break;
                }
            }

            if (!found) {
                Client c;
                c.address = clientAddr;
                clients.push_back(c);
            }

            LeaveCriticalSection(&cs);

            cout << "Client joined the chat." << endl;
            continue;
        }

        if (msg == "LEAVE") {
            EnterCriticalSection(&cs);

            for (int i = 0; i < (int)clients.size(); i++) {
                if (clients[i].address.sin_addr.s_addr ==
                    clientAddr.sin_addr.s_addr &&
                    clients[i].address.sin_port == clientAddr.sin_port) {
                    clients.erase(clients.begin() + i);
                    break;
                }
            }

            LeaveCriticalSection(&cs);

            cout << "Client left the chat." << endl;
            continue;
        }

        cout << "Received: " << msg << endl;

        EnterCriticalSection(&cs);

        for (auto &c : clients) {
            if (c.address.sin_port != clientAddr.sin_port ||
                c.address.sin_addr.s_addr != clientAddr.sin_addr.s_addr) {

                sendto(server, msg.c_str(), (int)msg.length(), 0,
                       (sockaddr*)&c.address, sizeof(c.address));
            }
        }

        LeaveCriticalSection(&cs);
    }

    return 0;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    InitializeCriticalSection(&cs);

    SOCKET server = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(9090);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&serverAddr, sizeof(serverAddr));

    cout << "UDP Chat Server Started..." << endl;
    cout << "Waiting for clients..." << endl;

    HANDLE thread = CreateThread(
        NULL, 0, receiveMessages, &server, 0, NULL
    );

    cout << "Press Enter to stop server." << endl;
    cin.get();

    closesocket(server);
    WaitForSingleObject(thread, 1000);
    CloseHandle(thread);

    DeleteCriticalSection(&cs);
    WSACleanup();

    return 0;
}
