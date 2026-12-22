#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    if(n <= 2) {
        cout << "accept positive integer greater than 2 only!" << endl;
        return 0;
    }
    for(int i = 0; i < n; ++i) {
        if(i == 0 || i == n-1) {
            for(int j = 0; j < n; ++j) {
                cout << "*";
                if(j != n-1) cout << " ";
            }
            cout << endl;
        } else {
            int s = 2*min(i, n-1-i);
            for(int j = 0; j < s; ++j) cout << " ";
            cout << "*";
            for(int j = 0; j < 2*n-3; ++j) cout << " ";
            cout << "*" << endl;
        }
    }
    return 0;
}