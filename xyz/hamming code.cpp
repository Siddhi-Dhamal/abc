
#include <iostream>
#include <vector>
#include <string>
#include <cmath>
using namespace std;

bool isParityPosition(int pos) {
    return (pos & (pos - 1)) == 0;
}

// Generate Hamming code
vector<int> encode(int ascii, int m) {
    int r = 0;

    while (pow(2, r) < m + r + 1)
        r++;

    int n = m + r;
    vector<int> code(n + 1, 0);

    // Place data bits
    for (int i = 1, j = m - 1; i <= n; i++) {
        if (!isParityPosition(i)) {
            code[i] = (ascii >> j) & 1;
            j--;
        }
    }

    // Calculate even parity bits
    for (int p = 1; p <= n; p *= 2) {
        int parity = 0;

        for (int i = 1; i <= n; i++) {
            if ((i & p) != 0)
                parity ^= code[i];
        }

        code[p] = parity;
    }

    return code;
}

// Detect and correct error
void decode(vector<int>& code) {
    int n = code.size() - 1;
    int syndrome = 0;

    for (int p = 1; p <= n; p *= 2) {
        int parity = 0;

        for (int i = 1; i <= n; i++) {
            if ((i & p) != 0)
                parity ^= code[i];
        }

        if (parity)
            syndrome += p;
    }

    if (syndrome == 0) {
        cout << "No error detected.\n";
    }
    else if (syndrome <= n) {
        cout << "Error detected at position: "
             << syndrome << endl;

        code[syndrome] ^= 1;

        cout << "Error corrected successfully.\n";
    }
    else {
        cout << "Invalid syndrome.\n";
        return;
    }

    cout << "Corrected code: ";
    for (int i = 1; i <= n; i++)
        cout << code[i];

    cout << endl;
}

int main() {
    string message;
    int m, errorPos;

    cout << "Enter ASCII type (7 or 8): ";
    cin >> m;

    if (m != 7 && m != 8) {
        cout << "Invalid ASCII type!";
        return 0;
    }

    cin.ignore();

    cout << "Enter message: ";
    getline(cin, message);

    cout << "Enter error position (0 for no error): ";
    cin >> errorPos;

    int n = m + 4;

    if (errorPos < 0 || errorPos > n) {
        cout << "Invalid error position!";
        return 0;
    }

    for (char ch : message) {
        int ascii = (unsigned char)ch;

        if (ascii >= (1 << m)) {
            cout << "Character not supported in "
                 << m << "-bit ASCII.\n";
            continue;
        }

        cout << "\nCharacter: " << ch << endl;

        vector<int> code = encode(ascii, m);

        cout << "Generated Hamming code: ";
        for (int i = 1; i <= n; i++)
            cout << code[i];

        cout << endl;

        // Introduce an artificial error
        if (errorPos != 0) {
            code[errorPos] ^= 1;
            cout << "Received code with error: ";
            for (int i = 1; i <= n; i++)
                cout << code[i];
            cout << endl;
        }

        decode(code);
    }

    return 0;
}
