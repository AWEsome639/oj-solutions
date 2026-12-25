#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string S;
    cin >> S;

    // Array to mark presence of each letter
    bool present[26] = {false};

    // Mark letters present in S
    for (char c : S) {
        present[c - 'a'] = true;
    }

    // Find the smallest missing letter
    for (int i = 0; i < 26; ++i) {
        if (!present[i]) {
            cout << char('a' + i) << endl;
            return 0;
        }
    }

    // All letters present
    cout << "None" << endl;
    return 0;
}
