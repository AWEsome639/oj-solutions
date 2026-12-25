#include <bits/stdc++.h>
using namespace std;

// Check if a string of length len is even (can be split into two equal halves)
bool is_even(const string& s, int len) {
    if (len % 2 != 0) return false;
    int half = len / 2;
    for (int i = 0; i < half; ++i) {
        if (s[i] != s[i + half]) return false;
    }
    return true;
}

int main() {
    string S;
    cin >> S;
    int n = S.size();
    // Try all possible lengths from n-1 down to 2
    for (int len = n - 1; len >= 2; --len) {
        if (len % 2 != 0) continue;
        if (is_even(S, len)) {
            cout << len << endl;
            return 0;
        }
    }
    // The problem guarantees there is always a solution
    return 0;
}
