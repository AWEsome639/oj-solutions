#include <bits/stdc++.h>
using namespace std;

// Check if X can be formed by one or more 100-yen coins
int main() {
    int X;
    cin >> X;
    // X must be at least 100 and a multiple of 100
    if (X >= 100 && X % 100 == 0) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    return 0;
}
