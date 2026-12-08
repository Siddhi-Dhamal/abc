
#include <iostream>
#include <string>
using namespace std;

// Perform modulo-2 division using XOR
string divideCRC(string data, string generator) {
    string temp = data;
    int n = generator.length();

    for (int i = 0; i <= (int)temp.length() - n; i++) {
        if (temp[i] == '1') {
            for (int j = 0; j < n; j++) {
                temp[i + j] =
                    (temp[i + j] == generator[j]) ? '0' : '1';
            }
        }
    }

    return temp.substr(temp.length() - n + 1);
}

int main() {
    string data, generator;

    cout << "Enter data bits: ";
    cin >> data;

    cout << "Enter generator bits: ";
    cin >> generator;

    if (data.empty() || generator.length() < 2 ||
        data.find_first_not_of("01") != string::npos ||
        generator.find_first_not_of("01") != string::npos ||
        generator[0] != '1' || generator.back() != '1') {
        cout << "Invalid binary input!";
        return 0;
    }

    // Append zeros to data
    string appended = data + string(generator.length() - 1, '0');

    // Calculate CRC remainder
    string remainder = divideCRC(appended, generator);

    // Generate codeword
    string codeword = data + remainder;

    cout << "\nCRC Remainder: " << remainder;
    cout << "\nTransmitted Codeword: " << codeword;

    // Simulate transmission error
    string received = codeword;
    int pos;

    cout << "\n\nEnter error position (0 for no error): ";
    cin >> pos;

    if (pos < 0 || pos > (int)received.length()) {
        cout << "Invalid position!";
        return 0;
    }

    if (pos != 0) {
        received[pos - 1] =
            (received[pos - 1] == '0') ? '1' : '0';
    }

    cout << "\nReceived Data: " << received;

    // Check received data
    string check = divideCRC(received, generator);

    cout << "\nReceiver Remainder: " << check;

    if (check.find('1') == string::npos)
        cout << "\nNo error detected.";
    else
        cout << "\nError detected in received data!";

    return 0;
}
