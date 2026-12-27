#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string line;
    int tc = 1;
    while (getline(cin, line)) {
        // strip trailing CR and spaces
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) {
            line.pop_back();
        }
        if (line == "-") break;
        if (line.empty()) continue;
        int bal = 0;
        int ans = 0;
        for (char c : line) {
            if (c == '0') {
                bal++;
            } else { // c == '1'
                bal--;
            }
            if (bal < 0) {
                ans++;
                bal += 2; // flip this '1' to '0'
            }
        }
        ans += bal / 2; // flip remaining unmatched '0's to '1'
        cout << tc << ". " << ans << "\n";
        tc++;
    }
    return 0;
}
