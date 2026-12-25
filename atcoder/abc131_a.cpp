#include <bits/stdc++.h>
using namespace std;

// Check if the security code is hard to enter
int main() {
    string S;
    cin >> S;
    // Check for any two consecutive same digits
    for (int i = 0; i < 3; ++i) {
        if (S[i] == S[i+1]) {
            cout << "Bad" << endl;
            return 0;
        }
    }
    cout << "Good" << endl;
    return 0;
}
