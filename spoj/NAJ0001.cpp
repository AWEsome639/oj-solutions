#include <bits/stdc++.h>
using namespace std;
struct Query { int x, y, idx; };
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int tc = 1; tc <= T; ++tc) {
        int N, M;
        scanf("%d %d", &N, &M);
        vector<int> a(N + 1);
        int maxA = 0;
        for (int i = 1; i <= N; ++i) { scanf("%d", &a[i]); if (a[i] > maxA) maxA = a[i]; }
        vector<vector<Query>> buckets(1001);
        for (int qi = 0; qi < M; ++qi) {
            int V, x, y;
            scanf("%d %d %d", &V, &x, &y);
            if (V <= 1000) buckets[V].push_back({x, y, qi});
        }
        vector<long long> ans(M, 0);
        vector<long long> pref(N + 1);
        for (int V = 1; V <= 1000; ++V) {
            if (buckets[V].empty()) continue;
            if (V > maxA) { for (auto &q : buckets[V]) ans[q.idx] = 0; continue; }
            pref[0] = 0;
            for (int i = 1; i <= N; ++i) {
                pref[i] = pref[i - 1] + ((a[i] % V == 0) ? (long long)a[i] : 0LL);
            }
            for (auto &q : buckets[V]) ans[q.idx] = pref[q.y] - pref[q.x - 1];
        }
        out += "Case #" + to_string(tc) + "\n";
        for (int i = 0; i < M; ++i) {
            out += to_string(ans[i]);
            out.push_back('\n');
        }
        if (tc < T) out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
