#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while(T--) {
        int X, Y;
        cin >> X >> Y;
        int a = X % 3, b = Y % 3;
        if(a == b) {
            cout << "DRAW\n";
        } else if((a == 0 && b == 2) || (a == 1 && b == 0) || (a == 2 && b == 1)) {
            cout << "GON\n";
        } else {
            cout << "KILLUA\n";
        }
    }
    return 0;
}