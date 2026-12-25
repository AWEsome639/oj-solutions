#include <bits/stdc++.h>
using namespace std;

// Check if the 4-digit number has three or more consecutive same digits
int main() {
    int N;
    cin >> N;
    string s = to_string(N);
    // Check for three consecutive same digits
    for (int i = 0; i <= 1; ++i) {
        if (s[i] == s[i+1] && s[i+1] == s[i+2]) {
            cout << "Yes" << endl;
            return 0;
        }
    }
    // Check for all four digits the same
    if (s[0] == s[1] && s[1] == s[2] && s[2] == s[3]) {
        cout << "Yes" << endl;
        return 0;
    }
    cout << "No" << endl;
    return 0;
}
