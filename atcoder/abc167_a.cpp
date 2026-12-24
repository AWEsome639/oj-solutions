#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string S, T;
    cin >> S >> T;
    // Check if T is S plus one character at the end
    if (T.substr(0, S.size()) == S && T.size() == S.size() + 1) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    return 0;
}
