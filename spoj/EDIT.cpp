#include <bits/stdc++.h>
using namespace std;

// Check if a character is uppercase
bool is_upper(char c) {
    return c >= 'A' && c <= 'Z';
}

// Check if a character is lowercase
bool is_lower(char c) {
    return c >= 'a' && c <= 'z';
}

int main() {
    string s;
    while (getline(cin, s)) {
        int n = s.size();
        // Pattern 1: start with uppercase, then alternate
        int cnt1 = 0;
        // Pattern 2: start with lowercase, then alternate
        int cnt2 = 0;
        for (int i = 0; i < n; ++i) {
            if (i % 2 == 0) {
                // Even index
                if (!is_upper(s[i])) cnt1++;
                if (!is_lower(s[i])) cnt2++;
            } else {
                // Odd index
                if (!is_lower(s[i])) cnt1++;
                if (!is_upper(s[i])) cnt2++;
            }
        }
        cout << min(cnt1, cnt2) << endl;
    }
    return 0;
}
