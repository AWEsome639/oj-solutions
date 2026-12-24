#include <bits/stdc++.h>
using namespace std;
struct Cand { int d, r, c, idx; };
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int n, k, c;
        scanf("%d %d %d", &n, &k, &c);
        vector<int> rr, cc;
        rr.reserve(k); cc.reserve(k);
        for (int i = 0; i < n; ++i) {
            static char line[205];
            scanf("%s", line);
            for (int j = 0; j < n; ++j) {
                if (line[j] == '*') { rr.push_back(i); cc.push_back(j); }
            }
        }
        int K = (int)rr.size();
        if (c <= 1 || K <= 1) { out += "0\n"; continue; }
        int need = min(c, K - 1);
        vector<vector<Cand>> top(K);
        vector<Cand> tmp;
        tmp.reserve(K);
        auto cmp = [](const Cand &a, const Cand &b) {
            if (a.d != b.d) return a.d < b.d;
            if (a.r != b.r) return a.r < b.r;
            if (a.c != b.c) return a.c < b.c;
            return a.idx < b.idx;
        };
        for (int u = 0; u < K; ++u) {
            tmp.clear();
            for (int v = 0; v < K; ++v) {
                if (v == u) continue;
                tmp.push_back({abs(rr[u] - rr[v]) + abs(cc[u] - cc[v]), rr[v], cc[v], v});
            }
            if (need < (int)tmp.size()) nth_element(tmp.begin(), tmp.begin() + need, tmp.end(), cmp);
            sort(tmp.begin(), tmp.begin() + need, cmp);
            top[u].assign(tmp.begin(), tmp.begin() + need);
        }
        vector<int> mark(K, 0);
        int stamp = 0;
        int best = INT_MAX;
        for (int s = 0; s < K; ++s) {
            ++stamp;
            mark[s] = stamp;
            int cur = s, cost = 0;
            for (int eaten = 1; eaten < c; ++eaten) {
                for (const Cand &cd : top[cur]) {
                    if (mark[cd.idx] != stamp) {
                        mark[cd.idx] = stamp;
                        cost += cd.d;
                        cur = cd.idx;
                        break;
                    }
                }
            }
            if (cost < best) best = cost;
        }
        out += to_string(best);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
