#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    while (cin >> s) {
        // Compute the remainder of the number for each digit value 1..9
        // by scanning the decimal digits left to right.
        int rem[10];
        for (int d = 1; d <= 9; d++) {
            int r = 0;
            for (size_t i = 0; i < s.size(); i++) {
                int cur = s[i] - '0';
                r = (r * 10 + cur) % d;
            }
            rem[d] = r;
        }

        int ans = 0;
        for (size_t i = 0; i < s.size(); i++) {
            int cur = s[i] - '0';
            // Digit 0 never divides a number.
            if (cur != 0 && rem[cur] == 0) {
                ans++;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
