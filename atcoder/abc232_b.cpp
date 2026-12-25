#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string S, T;
    cin >> S >> T;
    int n = S.size();

    // Calculate the shift needed for the first character
    int diff = (T[0] - S[0] + 26) % 26;

    // Check if all characters have the same shift
    for (int i = 1; i < n; ++i) {
        int cur_diff = (T[i] - S[i] + 26) % 26;
        if (cur_diff != diff) {
            cout << "No" << endl;
            return 0;
        }
    }
    cout << "Yes" << endl;
    return 0;
}
