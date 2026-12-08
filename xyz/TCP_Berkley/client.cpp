//g++ client.cpp -o client.exe -lws2_32
//.\client.exe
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

    cout << "Connected to server!\n";

    // Part A: Say Hello
    char hello[100] = {};

    recvAll(s, hello, sizeof(hello));

    cout << "Server says: " << hello << endl;

    char reply[100] = "Hello from Client";

    sendAll(s, reply, sizeof(reply));

    cout << "Hello message sent!\n";

    // Part B: Send File
    ifstream file("sample.txt", ios::binary | ios::ate);

    if (!file) {
        cout << "sample.txt not found!\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    streamsize size = file.tellg();

    if (size < 0 || size > 0xFFFFFFFFLL) {
        cout << "File size is not supported\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    file.seekg(0, ios::beg);

    uint32_t fileSize = (uint32_t)size;
    uint32_t netSize = htonl(fileSize);

    sendAll(s, (char*)&netSize, sizeof(netSize));

    char buffer[1024];

    cout << "\nSending file...\n";

    while (file.read(buffer, sizeof(buffer)) ||
           file.gcount() > 0) {

        int bytes = (int)file.gcount();

        if (!sendAll(s, buffer, bytes)) {
            cout << "File transfer failed\n";
            file.close();
            closesocket(s);
            WSACleanup();
            return 1;
        }
    }

    file.close();

    cout << "File sent successfully!\n";

    closesocket(s);
    WSACleanup();

    return 0;
}
