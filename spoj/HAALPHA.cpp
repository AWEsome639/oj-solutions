#include <bits/stdc++.h>
using namespace std;

static const int MOD = 10009;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    for (int cas = 1; cas <= T; ++cas) {
        string line;
        // read expression line (expression may contain '+')
        while (line.empty()) getline(cin, line);
        size_t sp = line.rfind(' ');
        string expr = line.substr(0, sp);
        int K = stoi(line.substr(sp + 1));

        int n;
        cin >> n;
        vector<string> words(n);
        vector<array<int,26>> cnt(n);
        for (int i = 0; i < n; ++i) {
            cin >> words[i];
            cnt[i].fill(0);
            for (char ch : words[i]) cnt[i][ch - 'a']++;
        }

        vector<string> terms;
        {
            stringstream ss(expr);
            string t;
            while (getline(ss, t, '+')) terms.push_back(t);
        }

        vector<long long> ans(K + 1, 0);

        for (const string &term : terms) {
            int L = (int)term.size();
            vector<int> F(1 << L, 0);
            for (int mask = 0; mask < (1 << L); ++mask) {
                int acc = 0;
                for (int w = 0; w < n; ++w) {
                    int v = 1;
                    for (int r = 0; r < L; ++r) {
                        if (mask >> r & 1) v *= cnt[w][term[r] - 'a'];
                    }
                    acc += v;
                }
                F[mask] = acc % MOD;
            }

            for (int d = 1; d <= K; ++d) {
                long long acc = 0;
                // enumerate all assignments f: [L] -> [d]
                vector<int> masks(d, 0);
                function<void(int)> dfs = [&](int pos) {
                    if (pos == L) {
                        long long prod = 1;
                        for (int m : masks) prod = prod * F[m] % MOD;
                        acc = (acc + prod) % MOD;
                        return;
                    }
                    for (int slot = 0; slot < d; ++slot) {
                        masks[slot] |= 1 << pos;
                        dfs(pos + 1);
                        masks[slot] &= ~(1 << pos);
                    }
                };
                dfs(0);
                ans[d] = (ans[d] + acc) % MOD;
            }
        }

        cout << "Case #" << cas << ":";
        for (int d = 1; d <= K; ++d) cout << ' ' << ans[d];
        cout << '\n';
    }
    return 0;
}
