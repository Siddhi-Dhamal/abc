
#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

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
        cout << "Connection failed!";
        closesocket(client);
        WSACleanup();
        return 1;
    }

    cout << "Connected to Server!\n";

    int choice;

    while (true)
    {
        cout << "\n1. Arithmetic Calculator";
        cout << "\n2. Trigonometric Calculator";
        cout << "\n3. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 3)
            break;

        string type, op;
        double a, b = 0;

        if (choice == 1)
        {
            type = "A";

            cout << "\n1. Addition";
            cout << "\n2. Subtraction";
            cout << "\n3. Multiplication";
            cout << "\n4. Division";
            cout << "\nEnter operation: ";

            int c;
            cin >> c;

            if (c == 1) op = "ADD";
            else if (c == 2) op = "SUB";
            else if (c == 3) op = "MUL";
            else if (c == 4) op = "DIV";
            else
            {
                cout << "Invalid choice\n";
                continue;
            }

            cout << "Enter two numbers: ";
            cin >> a >> b;
        }
        else if (choice == 2)
        {
            type = "T";

            cout << "\n1. SIN";
            cout << "\n2. COS";
            cout << "\n3. TAN";
            cout << "\nEnter operation: ";

            int c;
            cin >> c;

            if (c == 1) op = "SIN";
            else if (c == 2) op = "COS";
            else if (c == 3) op = "TAN";
            else
            {
                cout << "Invalid choice\n";
                continue;
            }

            cout << "Enter angle in degrees: ";
            cin >> a;
        }
        else
        {
            cout << "Invalid choice\n";
            continue;
        }

        string msg = type + " " + op + " " + to_string(a);

        if (type == "A")
            msg += " " + to_string(b);

        send(client, msg.c_str(), msg.length(), 0);

        char buffer[1024] = {0};

        int n = recv(client, buffer, sizeof(buffer) - 1, 0);

        if (n <= 0)
        {
            cout << "Server disconnected\n";
            break;
        }

        buffer[n] = '\0';

        cout << "\nServer Response: " << buffer << endl;
    }

    closesocket(client);
    WSACleanup();

    return 0;
}
