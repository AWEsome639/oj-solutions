#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    while (T--) {
        string s;
        cin >> s;
        int n = (int)s.size();

        // Prefix function: pi[i] is the longest proper border
        // of the prefix s[0..i].
        vector<int> pi(n, 0);
        for (int i = 1; i < n; ++i) {
            int j = pi[i - 1];
            while (j > 0 && s[i] != s[j]) {
                j = pi[j - 1];
            }
            if (s[i] == s[j]) ++j;
            pi[i] = j;
        }

        // For a fair coin, the expected waiting time is the sum of
        // 2^k over all border lengths k of the pattern, including k = n.
        unsigned long long answer = 0;
        int k = n;
        while (k > 0) {
            answer += (1ULL << k);
            k = pi[k - 1];
        }

        cout << answer << '\n';
    }

    return 0;
}
