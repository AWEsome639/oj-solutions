#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string S;
    cin >> S;
    // The base pattern
    string base = "oxx";
    // Since S can be up to length 10, we need to make a pattern at least 10+2=12 long
    // Try all possible starting offsets: 0, 1, 2
    for (int offset = 0; offset < 3; ++offset) {
        string pattern = "";
        // Build a pattern long enough to cover S
        while ((int)pattern.size() < (int)S.size() + 2) {
            pattern += base;
        }
        // Take substring starting from offset
        string sub = pattern.substr(offset, S.size());
        if (sub == S) {
            cout << "Yes" << endl;
            return 0;
        }
    }
    cout << "No" << endl;
    return 0;
}
