#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input strings S and T
    string S, T;
    cin >> S >> T;

    int n = S.size();
    int pos = n; // Default to the last position if not found earlier

    // Compare S and T character by character
    for (int i = 0; i < n; ++i) {
        if (S[i] != T[i]) {
            pos = i;
            break;
        }
    }

    // Output the 1-based position
    cout << pos + 1 << endl;
    return 0;
}
