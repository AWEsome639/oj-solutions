#include <cstdio>
#include <vector>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<vector<int> > g(n + 1);
    for (int i = 1; i < n; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    long long ans = 0;
    vector<vector<int> > cnt;
    for (int c = 1; c <= n; ++c) {
        int deg = (int)g[c].size();
        cnt.assign(deg, vector<int>());
        int maxd = 0;
        for (int bi = 0; bi < deg; ++bi) {
            int start = g[c][bi];
            vector<int> &vec = cnt[bi];
            vec.push_back(0);
            int head = 0;
            vector<int> dq;
            dq.push_back(start);
            vector<int> par;
            par.push_back(c);
            vector<int> dist;
            dist.push_back(1);
            while (head < (int)dq.size()) {
                int v = dq[head], p = par[head], dd = dist[head];
                ++head;
                if ((int)vec.size() <= dd) vec.resize(dd + 1, 0);
                ++vec[dd];
                if (dd > maxd) maxd = dd;
                for (int k = 0; k < (int)g[v].size(); ++k) {
                    int w = g[v][k];
                    if (w == p) continue;
                    dq.push_back(w);
                    par.push_back(v);
                    dist.push_back(dd + 1);
                }
            }
        }
        for (int d = 1; d <= maxd; ++d) {
            long long s1 = 0, s2 = 0, s3 = 0;
            for (int bi = 0; bi < deg; ++bi) {
                if (d < (int)cnt[bi].size()) {
                    long long t = cnt[bi][d];
                    s1 += t;
                    s2 += t * t;
                    s3 += t * t * t;
                }
            }
            ans += (s1 * s1 * s1 - 3 * s1 * s2 + 2 * s3) / 6;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
