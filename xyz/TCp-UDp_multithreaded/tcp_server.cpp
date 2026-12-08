//g++ tcp_server.cpp -o tcp_server.exe -std=c++11 -lws2_32
//.\tcp_server.exe
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <vector>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

vector<SOCKET> clients;
CRITICAL_SECTION cs;

// Send complete message
bool sendAll(SOCKET s, const char* data, int len)
{
    int sent = 0;

    while (sent < len)
    {
        int n = send(s, data + sent, len - sent, 0);

        if (n <= 0)
            return false;

        sent += n;
    }

    return true;
}

// Broadcast message to all clients
void broadcastMessage(string msg)
{
    EnterCriticalSection(&cs);

    for (int i = 0; i < (int)clients.size(); i++)
    {
        sendAll(clients[i], msg.c_str(), msg.length());
    }

    LeaveCriticalSection(&cs);
}

// Thread function for each client
DWORD WINAPI handleClient(LPVOID arg)
{
    SOCKET client = (SOCKET)arg;
    char buffer[1024];

    while (true)
    {
        int n = recv(client, buffer, sizeof(buffer), 0);

        if (n <= 0)
            break;

        string msg(buffer, n);

        cout << "Received: " << msg << endl;

        broadcastMessage(msg);
    }

    // Remove disconnected client
    EnterCriticalSection(&cs);

    for (int i = 0; i < (int)clients.size(); i++)
    {
        if (clients[i] == client)
        {
            clients.erase(clients.begin() + i);
            break;
        }
    }

    LeaveCriticalSection(&cs);

    closesocket(client);

    cout << "Client disconnected!\n";

    return 0;
}

int main()
{
    WSADATA wsa;

    WSAStartup(MAKEWORD(2, 2), &wsa);

    InitializeCriticalSection(&cs);

    SOCKET server;

    server = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr;

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));

    listen(server, 5);

    cout << "TCP Chat Server Started...\n";
    cout << "Waiting for clients...\n";

    while (true)
    {
        SOCKET client = accept(server, NULL, NULL);

        if (client == INVALID_SOCKET)
            continue;

        EnterCriticalSection(&cs);
        clients.push_back(client);
        LeaveCriticalSection(&cs);

        cout << "New client connected!\n";

        HANDLE thread = CreateThread(
            NULL, 0, handleClient,
            (LPVOID)client, 0, NULL
        );

        if (thread == NULL)
        {
            EnterCriticalSection(&cs);
            clients.pop_back();
            LeaveCriticalSection(&cs);
            closesocket(client);
        }
        else
        {
            CloseHandle(thread);
        }
    }

    closesocket(server);

    DeleteCriticalSection(&cs);

    WSACleanup();

    return 0;
}
