#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string s;
    cin >> s; // Read the 4-digit PIN as a string

    // Check if all digits are the same
    if (s[0] == s[1] && s[1] == s[2] && s[2] == s[3]) {
        cout << "Weak" << endl;
        return 0;
    }

    // Check if each digit follows the previous one (with wrap-around from 9 to 0)
    bool sequential = true;
    for (int i = 0; i < 3; ++i) {
        int curr = s[i] - '0';
        int next = s[i+1] - '0';
        if ((curr + 1) % 10 != next) {
            sequential = false;
            break;
        }
    }

    if (sequential) {
        cout << "Weak" << endl;
    } else {
        cout << "Strong" << endl;
    }

    return 0;
}
