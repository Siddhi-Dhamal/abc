//g++ server.cpp -o server.exe -lws2_32
//.\server.exe
#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <cstdint>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

bool sendAll(SOCKET s, const char* data, int len) {
    int total = 0;
    while (total < len) {
        int n = send(s, data + total, len - total, 0);
        if (n <= 0) return false;
        total += n;
    }
    return true;
}

bool recvAll(SOCKET s, char* data, int len) {
    int total = 0;
    while (total < len) {
        int n = recv(s, data + total, len - total, 0);
        if (n <= 0) return false;
        total += n;
    }
    return true;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 1);

    cout << "Server waiting for client...\n";

    SOCKET client = accept(server, NULL, NULL);

    cout << "Client connected!\n";

    // Part A: Say Hello
    char hello[100] = "Hello from Server";

    sendAll(client, hello, sizeof(hello));

    char reply[100] = {};

    recvAll(client, reply, sizeof(reply));

    cout << "Client says: " << reply << endl;

    // Part B: Receive File
    uint32_t netSize;

    if (!recvAll(client, (char*)&netSize, sizeof(netSize))) {
        cout << "File size not received\n";
        closesocket(client);
        closesocket(server);
        WSACleanup();
        return 1;
    }

    uint32_t fileSize = ntohl(netSize);

    ofstream file("received_file.txt", ios::binary);

    char buffer[1024];
    uint32_t received = 0;

    cout << "\nReceiving file...\n";

    while (received < fileSize) {
        int chunk = min((uint32_t)sizeof(buffer),
                        fileSize - received);

        if (!recvAll(client, buffer, chunk)) {
            cout << "File transfer failed\n";
            file.close();
            closesocket(client);
            closesocket(server);
            WSACleanup();
            return 1;
        }

        file.write(buffer, chunk);
        received += chunk;
    }

    file.close();

    cout << "File received successfully!\n";
    cout << "Saved as received_file.txt\n";

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
