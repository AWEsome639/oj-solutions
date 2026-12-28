#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
struct State {
    long long total = 0;
    vector<int> lc, ld;
    bool valid = false;
};
static bool betterCand(const State& a, int cost, int d, const State& b) {
    long long ct = a.total + cost + 1;
    if (!b.valid) return true;
    if (ct != b.total) return ct < b.total;
    int cl = (int)a.lc.size() + 1;
    if (cl != (int)b.lc.size()) return cl < (int)b.lc.size();
    int k = (int)a.lc.size();
    for (int i = 0; i < k; i++) {
        if (a.lc[i] != b.lc[i]) return a.lc[i] < b.lc[i];
    }
    if (cost != b.lc[k]) return cost < b.lc[k];
    for (int i = 0; i < k; i++) {
        if (a.ld[i] != b.ld[i]) return a.ld[i] < b.ld[i];
    }
    if (d != b.ld[k]) return d < b.ld[k];
    return false;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<string> tests;
    string line;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        tests.push_back(line);
        if ((int)tests.size() == 10) break;
    }
    const ull BASE = 911382323ULL;
    for (int tc = 0; tc < (int)tests.size(); tc++) {
        const string &s = tests[tc];
        int n = (int)s.size();
        vector<ull> pw(n + 2, 1), pref(n + 1, 0);
        for (int i = 1; i <= n + 1; i++) pw[i] = pw[i - 1] * BASE;
        for (int i = 0; i < n; i++) pref[i + 1] = pref[i] * BASE + (ull)(unsigned char)s[i] + 1;
        auto hashSub = [&](int l, int len) -> ull {
            return pref[l + len] - pref[l] * pw[len];
        };
        vector<vector<int>> lcost(n, vector<int>(n + 1, 0));
        vector<vector<int>> ldcnt(n, vector<int>(n + 1, 0));
        for (int i = 0; i < n; i++) {
            int m = n - i;
            vector<int> dp(m + 1, INT_MAX), dc(m + 1, INT_MAX);
            dp[0] = 0; dc[0] = 0;
            for (int L = 1; L <= m; L++) {
                dp[L] = dp[L - 1] + 1;
                dc[L] = dc[L - 1];
                if (L % 2 == 0) {
                    int h = L / 2;
                    if (hashSub(i, h) == hashSub(i + h, h)) {
                        int c2 = dp[h] + 1, d2 = dc[h] + 1;
                        if (c2 < dp[L] || (c2 == dp[L] && d2 < dc[L])) {
                            dp[L] = c2; dc[L] = d2;
                        }
                    }
                }
                lcost[i][i + L] = dp[L];
                ldcnt[i][i + L] = dc[L];
            }
        }
        vector<State> best(n + 1);
        vector<int> prevPos(n + 1, -1);
        best[0].valid = true;
        best[0].total = 1; // final terminating newline
        for (int i = 0; i < n; i++) {
            if (!best[i].valid) continue;
            for (int j = i + 1; j <= n; j++) {
                int cost = lcost[i][j], d = ldcnt[i][j];
                if (betterCand(best[i], cost, d, best[j])) {
                    best[j].total = best[i].total + cost + 1;
                    best[j].lc = best[i].lc;
                    best[j].lc.push_back(cost);
                    best[j].ld = best[i].ld;
                    best[j].ld.push_back(d);
                    best[j].valid = true;
                    prevPos[j] = i;
                }
            }
        }
        if (tc > 0) cout << '\n';
        cout << best[n].total << '\n';
        vector<pair<int,int>> blocks;
        for (int p = n; p > 0; p = prevPos[p]) blocks.push_back({prevPos[p], p});
        reverse(blocks.begin(), blocks.end());
        for (auto &blk : blocks) {
            int a = blk.first, b = blk.second;
            int m = b - a;
            vector<int> dp(m + 1, INT_MAX), dc(m + 1, INT_MAX), choice(m + 1, -1);
            dp[0] = 0; dc[0] = 0;
            for (int L = 1; L <= m; L++) {
                dp[L] = dp[L - 1] + 1;
                dc[L] = dc[L - 1];
                choice[L] = 0; // typed char
                if (L % 2 == 0) {
                    int h = L / 2;
                    if (hashSub(a, h) == hashSub(a + h, h)) {
                        int c2 = dp[h] + 1, d2 = dc[h] + 1;
                        if (c2 < dp[L] || (c2 == dp[L] && d2 < dc[L])) {
                            dp[L] = c2; dc[L] = d2; choice[L] = 1; // 'd'
                        }
                    }
                }
            }
            string keys;
            int L = m;
            while (L > 0) {
                if (choice[L] == 1) { keys.push_back('d'); L /= 2; }
                else { keys.push_back(s[a + L - 1]); L--; }
            }
            reverse(keys.begin(), keys.end());
            cout << keys << '\n';
        }
    }
    return 0;
}
