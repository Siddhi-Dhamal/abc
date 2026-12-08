//g++ dns.cpp -o dns.exe -lws2_32
//.\dns.exe

// Enter Domain Name: google.com
// 
// IP Addresses:
// 142.250.183.14

#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    int choice;

    cout << "===== DNS LOOKUP =====" << endl;
    cout << "1. Domain Name to IP Address" << endl;
    cout << "2. IP Address to Domain Name" << endl;
    cout << "Enter choice: ";
    cin >> choice;

    char input[256];

    if (choice == 1) {
        cout << "Enter Domain Name: ";
        cin >> input;

        struct hostent *host = gethostbyname(input);

        if (host == NULL) {
            cout << "DNS lookup failed!" << endl;
        }
        else {
            cout << "IP Addresses:" << endl;

            for (int i = 0; host->h_addr_list[i] != NULL; i++) {
                struct in_addr addr;
                memcpy(&addr, host->h_addr_list[i],
                       sizeof(addr));

                cout << inet_ntoa(addr) << endl;
            }
        }
    }

    else if (choice == 2) {
        cout << "Enter IP Address: ";
        cin >> input;

        struct in_addr addr;
        addr.s_addr = inet_addr(input);

        struct hostent *host = gethostbyaddr(
            (char*)&addr,
            sizeof(addr),
            AF_INET
        );

        if (host == NULL) {
            cout << "Reverse DNS lookup failed!" << endl;
        }
        else {
            cout << "Domain Name: "
                 << host->h_name << endl;
        }
    }

    else {
        cout << "Invalid choice!" << endl;
    }

    WSACleanup();

    return 0;
}
