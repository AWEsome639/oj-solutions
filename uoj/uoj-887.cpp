// UOJ #887 【UNR #8】最酷的排列 -- standard IO (no grader.h / no quiz => needs main)
//  n <= 8 : EXACT — BFS over every state reachable by interval-sort ops
//  n >  8 : heuristic (greedy on necessary interval [L(p),R(p)]), NOT proven optimal
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <algorithm>
#include <queue>
#include <string>

using namespace std;
typedef long long ll;

static const int NB = 1 << 24;          // <=8 elems * 3 bits compressed value
static unsigned char *vis = NULL;
static vector<uint32_t> touched;

static inline uint32_t enc(const int *v, int n) {
    uint32_t k = 0;
    for (int i = 0; i < n; i++) k = (k << 3) | (uint32_t)(v[i] & 7);
    return k;
}
static inline void dec(uint32_t k, int n, int *v) {
    for (int i = n - 1; i >= 0; i--) { v[i] = (int)(k & 7u); k >>= 3; }
}

struct BIT {
    vector<int> t; int n;
    void init(int n_) { n = n_; t.assign((size_t)n + 1, 0); }
    void add(int i) { for (; i <= n; i += i & -i) t[i]++; }
    int qry(int i) const { int s = 0; for (; i > 0; i -= i & -i) s += t[i]; return s; }
};

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vis = (unsigned char*)malloc((size_t)NB);
    if (!vis) return 1;
    memset(vis, 0, (size_t)NB);
    vector<int> a; vector<ll> out; out.reserve((size_t)T);
    int overflow = 0;

    while (T--) {
        int n;
        if (scanf("%d", &n) != 1) break;
        a.assign((size_t)n, 0);
        for (int i = 0; i < n; i++) scanf("%d", &a[i]);
        vector<char> bs((size_t)n + 2, 0);
        for (int i = 0; i < n; i++) { int ch; do { ch = getchar(); } while (ch == ' ' || ch == '\n' || ch == '\r'); bs[i] = (char)ch; }

        vector<int> srt(a.begin(), a.end());
        sort(srt.begin(), srt.end());
        srt.erase(unique(srt.begin(), srt.end()), srt.end());
        int m = (int)srt.size();
        vector<int> rk((size_t)n);
        for (int i = 0; i < n; i++) rk[i] = (int)(lower_bound(srt.begin(), srt.end(), a[i]) - srt.begin()) + 1;

        if (n <= 8) {
            int c[8];
            for (int i = 0; i < n; i++) c[i] = rk[i] - 1;
            // independent lower bound (necessary condition only)
            ll lb = 0;
            for (int i = 0; i < n; i++) if (bs[i] == '1') {
                int best = 0x7fffffff;
                for (int p = 0; p < n; p++) {
                    int kl = 0, kr = 0;
                    for (int q = 0; q < p; q++) if (a[q] < a[p]) kl++;
                    for (int q = p + 1; q < n; q++) if (a[q] > a[p]) kr++;
                    if (kl <= i && i <= n - 1 - kr) best = min(best, a[p]);
                }
                if (best == 0x7fffffff) best = a[i];
                lb += best;
            }
            ll best = 0;
            for (int i = 0; i < n; i++) if (bs[i] == '1') best += a[i];

            touched.clear();
            vector<uint32_t> q;
            uint32_t st = enc(c, n);
            vis[st] = 1; touched.push_back(st); q.push_back(st);
            int cur[8]; size_t head = 0;
            while (head < q.size() && best > lb) {
                uint32_t k = q[head++];
                dec(k, n, cur);
                ll s = 0;
                for (int i = 0; i < n; i++) if (bs[i] == '1') s += (ll)srt[cur[i]];
                if (s < best) best = s;
                for (int l = 0; l < n; l++) for (int r = l + 1; r < n; r++) {
                    int seg[8]; bool same = true;
                    for (int i = 0; i < n; i++) seg[i] = cur[i];
                    sort(seg + l, seg + r + 1);
                    for (int i = l; i <= r; i++) if (seg[i] != cur[i]) { same = false; break; }
                    if (same) continue;
                    uint32_t nk = enc(seg, n);
                    if (!vis[nk]) { vis[nk] = 1; touched.push_back(nk); q.push_back(nk); }
                }
            }
            for (size_t i = 0; i < touched.size(); i++) vis[touched[i]] = 0;
            out.push_back(best);
        } else {
            vector<int> L((size_t)n), R((size_t)n);
            BIT bit; bit.init(m);
            for (int i = 0; i < n; i++) { L[i] = 1 + bit.qry(rk[i] - 1); bit.add(rk[i]); }
            bit.init(m);
            for (int i = n - 1; i >= 0; i--) {
                int total = n - 1 - i;
                int greater = total - bit.qry(rk[i]);      // ranks > rk[i]
                R[i] = n - greater;
                bit.add(rk[i]);
            }
            vector<vector<int> > addAt((size_t)n + 2);
            for (int p = 0; p < n; p++) addAt[L[p]].push_back(p);
            priority_queue<pair<int,int>, vector<pair<int,int> >, greater<pair<int,int> > > pq;
            ll ans = 0;
            for (int i = 1; i <= n; i++) {
                for (size_t j = 0; j < addAt[i].size(); j++) pq.push(make_pair(a[addAt[i][j]], R[addAt[i][j]]));
                while (!pq.empty() && pq.top().second < i) pq.pop();
                if (bs[i - 1] == '1') {
                    if (pq.empty()) { ans += a[i - 1]; overflow++; }
                    else { ans += pq.top().first; pq.pop(); }
                }
            }
            out.push_back(ans);
        }
    }
    for (size_t i = 0; i < out.size(); i++) printf("%lld\n", out[i]);
    if (overflow) fprintf(stderr, "assert-fail: empty pool %d times\n", overflow);
    return 0;
}
