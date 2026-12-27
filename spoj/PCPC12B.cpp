#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    cin.ignore(); // ignore newline after n

    for (int i = 0; i < n; ++i) {
        string line;
        getline(cin, line);

        // remove spaces
        string s;
        for (char c : line) {
            if (c != ' ') s.push_back(c);
        }

        if (s.empty()) {
            cout << 0 << '\n';
            continue;
        }

        // count vowels
        long long v = 0;
        for (char c : s) {
            if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
                ++v;
            }
        }

        // compute d: sum of abs diff of adjacent in circle
        long long d = 0;
        int len = (int)s.size();
        if (len == 1) {
            d = 0;
        } else {
            for (int j = 0; j < len; ++j) {
                int nxt = (j + 1) % len;
                d += abs((int)s[j] - (int)s[nxt]);
            }
        }

        long long score = v * d;
        cout << score << '\n';
    }

    return 0;
}
