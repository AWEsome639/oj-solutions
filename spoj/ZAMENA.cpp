#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<string> ids(N);
    for (int i = 0; i < N; ++i) cin >> ids[i];
    int L = (int)ids[0].size();
    int pw[8];
    pw[0] = 1;
    for (int i = 1; i <= 7; ++i) pw[i] = pw[i - 1] * 10;
    unordered_map<int, int> best;
    best.reserve(N * 2 + 10);
    best.max_load_factor(0.7f);
    int answer = 0;
    for (int idx = 0; idx < N; ++idx) {
        const string &s = ids[idx];
        int cur = 0;
        for (int i = 0; i < L; ++i) cur = cur * 10 + (s[i] - '0');
        int dp = 0;
        auto itSelf = best.find(cur);
        if (itSelf != best.end()) dp = max(dp, itSelf->second);
        for (int pos = 0; pos < L; ++pos) {
            int orig = s[pos] - '0';
            int mul = pw[L - 1 - pos];
            for (int d = 0; d <= 9; ++d) {
                if (d == orig) continue;
                int nb = cur + (d - orig) * mul;
                auto it = best.find(nb);
                if (it != best.end()) {
                    dp = max(dp, it->second + abs(d - orig));
                }
            }
        }
        auto it = best.find(cur);
        if (it == best.end()) best[cur] = dp;
        else if (dp > it->second) it->second = dp;
        if (dp > answer) answer = dp;
    }
    cout << answer << '\n';
    return 0;
}
