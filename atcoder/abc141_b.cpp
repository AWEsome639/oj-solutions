#include <bits/stdc++.h>
using namespace std;

// Check if S is easily playable
int main() {
    string S;
    cin >> S;
    int n = S.size();
    for (int i = 0; i < n; ++i) {
        // Odd positions: i=0,2,4,... (1st,3rd,...)
        if (i % 2 == 0) {
            // Must be R, U, or D
            if (S[i] != 'R' && S[i] != 'U' && S[i] != 'D') {
                cout << "No" << endl;
                return 0;
            }
        } else {
            // Even positions: i=1,3,5,... (2nd,4th,...)
            // Must be L, U, or D
            if (S[i] != 'L' && S[i] != 'U' && S[i] != 'D') {
                cout << "No" << endl;
                return 0;
            }
        }
    }
    cout << "Yes" << endl;
    return 0;
}
