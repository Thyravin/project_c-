#pragma once
#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

int readNumber(string choose,int min,int max){
    int choie;
    cout << "Please enter a number from " << min << " to " << max << ".\n";
    while (true) {
        cout<<"Number:";
        if (cin >> choie && choie >= min && choie <= max) {
            cin.ignore(10000, '\n');       // remove the rest of the line
            return choie;
        }
        if (cin.eof()) {                    // input closed (Ctrl+Z / Ctrl+D)
            cout << "\nInput closed. Goodbye!\n";
            exit(0);
        }
        cin.clear();                        // clear the error (for example letters)
        cin.ignore(10000, '\n');            // throw away the bad line
        cout << "Invalid input. Please enter a number from " << min << " to " << max << ".\n";
    }
}
