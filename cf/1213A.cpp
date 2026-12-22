#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, x, odd=0, even=0;
    cin >> n;
    for(int i=0;i<n;++i){
        cin >> x;
        if(x%2) ++odd;
        else ++even;
    }
    cout << min(odd, even) << endl;
    return 0;
}