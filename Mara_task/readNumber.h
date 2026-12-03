#pragma once
#include <iostream>
#include <string>
using namespace std;

int readNumber(string choose,int min,int max){
    int choie;
    cout << "Please enter a number from " << min << " to " << max << ".\n";
    cout<<"Number:";cin>>choie;
    return choie;
    
}
