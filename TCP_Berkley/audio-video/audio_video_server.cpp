//g++ audio_video_server.cpp -o audio_video_server.exe -lws2_32
//.\audio_video_server.exe
#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <cstdint>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

bool recvAll(SOCKET s, char* data, int size)
{
    int received = 0;

    while (received < size)
    {
        int n = recv(s, data + received,
                     size - received, 0);

        if (n <= 0)
            return false;

        received += n;
    }

    return true;
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server, client;
    sockaddr_in addr;

    server = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 5);

    cout << "Receiver waiting for sender...\n";

    client = accept(server, NULL, NULL);

    cout << "Sender connected!\n";

    // Receive filename length
    uint32_t nameLen;

    if (!recvAll(client, (char*)&nameLen, sizeof(nameLen)))
        return 1;

    nameLen = ntohl(nameLen);

    if (nameLen == 0 || nameLen > 255)
        return 1;

    // Receive filename
    char filename[256] = {0};

    if (!recvAll(client, filename, nameLen))
        return 1;

    filename[nameLen] = '\0';

    // Remove directory information
    string name = filename;
    size_t pos = name.find_last_of("/\\");

    if (pos != string::npos)
        name = name.substr(pos + 1);

    // Receive file size as 20-character decimal
    char sizeBuffer[20];

    if (!recvAll(client, sizeBuffer, 20))
        return 1;

    uint64_t fileSize = 0;

    for (int i = 0; i < 20; i++)
    {
        if (sizeBuffer[i] < '0' || sizeBuffer[i] > '9')
            return 1;

        fileSize = fileSize * 10 +
                   (sizeBuffer[i] - '0');
    }

    cout << "Receiving file: " << name << endl;
    cout << "File size: " << fileSize << " bytes\n";

    // Save received file
    ofstream file("received_" + name, ios::binary);

    if (!file)
    {
        cout << "Cannot create output file!\n";
        return 1;
    }

    char buffer[4096];
    uint64_t total = 0;

    while (total < fileSize)
    {
        int chunk = (int)min((uint64_t)sizeof(buffer),
                             fileSize - total);

        if (!recvAll(client, buffer, chunk))
        {
            cout << "Transfer interrupted!\n";
            file.close();
            closesocket(client);
            closesocket(server);
            WSACleanup();
            return 1;
        }

        file.write(buffer, chunk);
        total += chunk;
    }

    file.close();

    cout << "\nFile received successfully!\n";
    cout << "Saved as: received_" << name << endl;

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
