#include <bits/stdc++.h>
using namespace std;

// Count ASCII frequencies, pick highest count, tie smallest ASCII

int main() {
    string s;
    getline(cin, s);
    // Remove trailing '\r' if present (for Windows line endings)
    if (!s.empty() && s.back() == '\r') s.pop_back();

    int freq[128] = {0}; // ASCII table size

    for (char c : s) {
        freq[(unsigned char)c]++;
    }

    int max_freq = 0;
    char ans = 127; // Highest ASCII char in range

    for (int i = 0; i < 128; ++i) {
        if (freq[i] > max_freq || (freq[i] == max_freq && i < ans)) {
            max_freq = freq[i];
            ans = (char)i;
        }
    }

    cout << ans << endl;
    return 0;
}
