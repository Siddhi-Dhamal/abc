//g++ arithmatic_sender.cpp -o arithmatic_sender.exe -lws2_32
//.\arithmatic_sender.exe
#include <iostream>
#include <winsock2.h>
#include <cmath>
#include <sstream>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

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

    cout << "Server waiting for client...\n";

    client = accept(server, NULL, NULL);
    cout << "Client connected!\n";

    char buffer[1024];

    while (true)
    {
        int n = recv(client, buffer, sizeof(buffer) - 1, 0);

        if (n <= 0)
            break;

        buffer[n] = '\0';

        stringstream ss(buffer);
        string type, op;
        double a, b = 0, result = 0;

        ss >> type >> op >> a;

        if (type == "A")
        {
            ss >> b;

            if (op == "ADD")
                result = a + b;
            else if (op == "SUB")
                result = a - b;
            else if (op == "MUL")
                result = a * b;
            else if (op == "DIV")
            {
                if (b == 0)
                {
                    send(client, "Error: Division by zero", 24, 0);
                    continue;
                }
                result = a / b;
            }
            else
            {
                send(client, "Invalid operation", 18, 0);
                continue;
            }
        }
        else if (type == "T")
        {
            const double PI = 3.141592653589793;
            double rad = a * PI / 180.0;

            if (op == "SIN")
                result = sin(rad);
            else if (op == "COS")
                result = cos(rad);
            else if (op == "TAN")
            {
                if (fabs(cos(rad)) < 1e-10)
                {
                    send(client, "Undefined result", 16, 0);
                    continue;
                }
                result = tan(rad);
            }
            else
            {
                send(client, "Invalid operation", 18, 0);
                continue;
            }
        }
        else
        {
            send(client, "Invalid calculator type", 23, 0);
            continue;
        }

        string answer = "Result: " + to_string(result);
        send(client, answer.c_str(), answer.length(), 0);
    }

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
