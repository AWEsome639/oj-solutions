#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long T;
    while (cin >> N >> T) {
        const int INF = 1e9;
        vector<vector<int>> best(7, vector<int>(1002, INF));
        int maxQ = 0;
        for (int i = 0; i < N; i++) {
            int type, p, q;
            if (!(cin >> type >> p >> q)) { type = 0; break; }
            if (type >= 1 && type <= 6 && q >= 0 && q <= 1001) {
                best[type][q] = min(best[type][q], p);
                maxQ = max(maxQ, q);
            }
        }
        // suffix min price for quality >= q
        vector<vector<int>> suf(7, vector<int>(1002, INF));
        for (int t = 1; t <= 6; t++) {
            int cur = INF;
            for (int q = 1000; q >= 0; q--) {
                cur = min(cur, best[t][q]);
                suf[t][q] = cur;
            }
        }
        int ans = 0;
        for (int q = maxQ; q >= 1 && q <= 1000; q--) {
            long long cost = 0;
            bool ok = true;
            for (int t = 1; t <= 6; t++) {
                if (suf[t][q] >= INF) { ok = false; break; }
                cost += suf[t][q];
            }
            if (ok && cost <= T) { ans = q; break; }
        }
        cout << ans << '\n';
    }
    return 0;
}
