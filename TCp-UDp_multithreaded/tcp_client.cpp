//g++ tcp_client.cpp -o tcp_client.exe -std=c++11 -lws2_32
//.\tcp_client.exe
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

SOCKET client;

// Thread function to receive messages
DWORD WINAPI receiveMessages(LPVOID arg)
{
    char buffer[1024];

    while (true)
    {
        int n = recv(client, buffer, sizeof(buffer), 0);

        if (n <= 0)
            break;

        cout << "\nMessage: " << string(buffer, n) << endl;
        cout << "Enter message: ";
        cout.flush();
    }

    return 0;
}

int main()
{
    WSADATA wsa;

    WSAStartup(MAKEWORD(2, 2), &wsa);

    client = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(client, (sockaddr*)&server,
                sizeof(server)) == SOCKET_ERROR)
    {
        cout << "Connection failed!\n";

        closesocket(client);
        WSACleanup();

        return 1;
    }

    cout << "Connected to TCP Chat Server!\n";

    // Create receiving thread
    HANDLE receiver = CreateThread(
        NULL, 0, receiveMessages,
        NULL, 0, NULL
    );

    if (receiver == NULL)
    {
        cout << "Thread creation failed!\n";
        closesocket(client);
        WSACleanup();
        return 1;
    }

    string msg;

    while (true)
    {
        cout << "Enter message: ";
        getline(cin, msg);

        if (msg == "exit")
            break;

        msg += "\n";

        int sent = send(client, msg.c_str(),
                        msg.length(), 0);

        if (sent <= 0)
            break;
    }

    // Disconnect and stop receiving thread
    shutdown(client, SD_BOTH);

    WaitForSingleObject(receiver, INFINITE);

    CloseHandle(receiver);

    closesocket(client);

    WSACleanup();

    cout << "Disconnected from server!\n";

    return 0;
}
