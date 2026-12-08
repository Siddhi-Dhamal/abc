
#include <iostream>
#include <string>
using namespace std;

int main()
{
    string data;

    cout << "Enter binary data: ";
    cin >> data;

    // 1. Unipolar NRZ
    cout << "\n1. Unipolar NRZ: ";
    for(int i = 0; i < data.length(); i++)
    {
        if(data[i] == '1')
            cout << "+1 ";
        else
            cout << "0 ";
    }

    // 2. Polar NRZ-L
    cout << "\n2. Polar NRZ-L: ";
    for(int i = 0; i < data.length(); i++)
    {
        if(data[i] == '1')
            cout << "+1 ";
        else
            cout << "-1 ";
    }

    // 3. NRZ-I
    cout << "\n3. NRZ-I: ";
    int level = -1;

    for(int i = 0; i < data.length(); i++)
    {
        if(data[i] == '1')
            level = -level;

        cout << level << " ";
    }

    // 4. Bipolar AMI
    cout << "\n4. Bipolar AMI: ";
    int last = -1;

    for(int i = 0; i < data.length(); i++)
    {
        if(data[i] == '0')
            cout << "0 ";
        else
        {
            last = -last;
            cout << last << " ";
        }
    }

    // 5. Manchester Encoding
    cout << "\n5. Manchester: ";
    for(int i = 0; i < data.length(); i++)
    {
        if(data[i] == '1')
            cout << "LOW-HIGH ";
        else
            cout << "HIGH-LOW ";
    }

    // 6. Differential Manchester
    cout << "\n6. Differential Manchester: ";

    int previous = 1;

    for(int i = 0; i < data.length(); i++)
    {
        int first, second;

        // Always transition in the middle
        if(data[i] == '0')
            previous = -previous;

        first = previous;
        second = -previous;

        cout << first << " " << second << " ";

        previous = second;
    }

    cout << endl;

    return 0;
}
