
#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <string>
#include <iomanip>
#include <sstream>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

bool sendAll(SOCKET s, const char* data, int size)
{
    int sent = 0;

    while (sent < size)
    {
        int n = send(s, data + sent,
                     size - sent, 0);

        if (n <= 0)
            return false;

        sent += n;
    }

    return true;
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET client;
    sockaddr_in server;

    client = socket(AF_INET, SOCK_STREAM, 0);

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

    cout << "Connected to receiver!\n";

    string path;

    cout << "Enter audio/video file path: ";
    cin >> ws;
    getline(cin, path);

    ifstream file(path, ios::binary);

    if (!file)
    {
        cout << "File not found!\n";
        closesocket(client);
        WSACleanup();
        return 1;
    }

    // Extract filename
    size_t pos = path.find_last_of("/\\");
    string filename = (pos == string::npos)
                      ? path : path.substr(pos + 1);

    if (filename.empty() || filename.size() > 255)
    {
        cout << "Invalid filename!\n";
        closesocket(client);
        WSACleanup();
        return 1;
    }

    // Get file size
    file.seekg(0, ios::end);
    uint64_t fileSize = (uint64_t)file.tellg();
    file.seekg(0, ios::beg);

    // Send filename length
    uint32_t nameLen = htonl((uint32_t)filename.length());

    if (!sendAll(client, (char*)&nameLen, sizeof(nameLen)) ||
        !sendAll(client, filename.c_str(), (int)filename.length()))
    {
        cout << "Sending failed!\n";
        closesocket(client);
        WSACleanup();
        return 1;
    }

    // Send file size as 20 digit decimal
    ostringstream ss;
    ss << setw(20) << setfill('0') << fileSize;

    string sizeHeader = ss.str();

    if (!sendAll(client, sizeHeader.c_str(), 20))
    {
        cout << "Sending failed!\n";
        closesocket(client);
        WSACleanup();
        return 1;
    }

    // Send file contents
    char buffer[4096];
    uint64_t total = 0;

    while (file)
    {
        file.read(buffer, sizeof(buffer));
        int bytes = (int)file.gcount();

        if (bytes <= 0)
            break;

        if (!sendAll(client, buffer, bytes))
        {
            cout << "Transfer failed!\n";
            file.close();
            closesocket(client);
            WSACleanup();
            return 1;
        }

        total += bytes;
    }

    file.close();

    cout << "\nFile sent successfully!\n";
    cout << "Filename: " << filename << endl;
    cout << "Bytes sent: " << total << endl;

    closesocket(client);
    WSACleanup();

    return 0;
}
