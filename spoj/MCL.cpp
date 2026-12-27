#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string line;
    // Read each line until EOF
    while (getline(cin, line)) {
        int cnt[26] = {0}; // Count for each letter A-Z
        for (char ch : line) {
            unsigned char uc = (unsigned char)ch;
            if (uc >= 'A' && uc <= 'Z') cnt[uc - 'A']++;
            else if (uc >= 'a' && uc <= 'z') cnt[uc - 'a']++;
        }
        int max_cnt = -1, idx = 0;
        for (int i = 0; i < 26; ++i) {
            if (cnt[i] > max_cnt) {
                max_cnt = cnt[i];
                idx = i;
            }
        }
        // Output result
        cout << char('A' + idx) << " " << max_cnt << endl;
    }
    return 0;
}
