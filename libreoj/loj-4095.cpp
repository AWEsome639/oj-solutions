#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<int> headv, tov, nxtv;

static inline int popcount64(unsigned long long x) {
    x = x - ((x >> 1) & 0x5555555555555555ULL);
    x = (x & 0x3333333333333333ULL) + ((x >> 2) & 0x3333333333333333ULL);
    x = (x + (x >> 4)) & 0x0F0F0F0F0F0F0F0FULL;
    return (int)((x * 0x0101010101010101ULL) >> 56);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> n >> m)) return 0;
    headv.assign(n + 1, -1);
    tov.resize(2 * m);
    nxtv.resize(2 * m);
    int ec = 0;
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        tov[ec] = v; nxtv[ec] = headv[u]; headv[u] = ec++;
        tov[ec] = u; nxtv[ec] = headv[v]; headv[v] = ec++;
    }
    vector<int> d(n + 1);
    vector<int> sources;
    int zeroSource = -1;
    for (int i = 1; i <= n; i++) {
        cin >> d[i];
        if (d[i] >= 0) sources.push_back(i);
        if (d[i] == 0) zeroSource = i;
    }
    if (sources.empty()) {
        // no information: every city is possible
        printf("%d\n", n);
        for (int i = 1; i <= n; i++) printf("%d%c", i, i == n ? '\n' : ' ');
        return 0;
    }
    if (zeroSource != -1) {
        // The hotel must be at a vertex with d=0; check it directly.
        vector<int> dist(n + 1, -1);
        vector<int> q; q.reserve(n + 1);
        dist[zeroSource] = 0; q.push_back(zeroSource);
        for (size_t qi = 0; qi < q.size(); qi++) {
            int u = q[qi];
            for (int e = headv[u]; e != -1; e = nxtv[e]) {
                int v = tov[e];
                if (dist[v] == -1) { dist[v] = dist[u] + 1; q.push_back(v); }
            }
        }
        bool ok = true;
        for (int i = 1; i <= n; i++)
            if (d[i] >= 0 && dist[i] != d[i]) { ok = false; break; }
        if (ok) printf("1\n%d\n", zeroSource);
        else printf("0\n");
        return 0;
    }
    int tot = (int)sources.size();
    int maxD = 0;
    for (size_t i = 0; i < sources.size(); i++) maxD = max(maxD, d[sources[i]]);

    vector<char> bad(n + 1, 0);
    vector<int> cnt(n + 1, 0);
    vector<int> dis(n + 1, -1);
    vector<int> bucketHead(n + 1, -1);
    vector<int> nextSrc(tot, -1);
    const int BS = 4096;
    vector<int> active, nextActive;
    active.reserve(n + 1); nextActive.reserve(n + 1);
    vector<int> touched; touched.reserve(n + 1); // vertices whose dis was set in this block

    for (int start = 0; start < tot; start += BS) {
        int bcnt = min(BS, tot - start);
        int W = (bcnt + 63) >> 6;
        int words = W;
        // allocate bitsets for n+1 vertices, only W words each
        static vector<unsigned long long> bs;
        bs.assign((size_t)(n + 1) * words, 0ULL);
        for (int i = 0; i <= n; i++) dis[i] = -1;
        for (int i = 1; i <= n; i++) bucketHead[i] = -1;
        touched.clear();
        for (int i = 0; i < bcnt; i++) {
            int s = sources[start + i];
            nextSrc[i] = bucketHead[d[s]];
            bucketHead[d[s]] = i;
        }
        // set self bits for sources
        for (int i = 0; i < bcnt; i++) {
            int s = sources[start + i];
            bs[(size_t)s * words + (i >> 6)] |= (1ULL << (i & 63));
        }
        active.clear(); nextActive.clear();
        // Walk remaining distance levels from high to low
        for (int lev = maxD; lev >= 1; lev--) {
            // add sources whose required distance == lev
            for (int idx = bucketHead[lev]; idx != -1; idx = nextSrc[idx]) {
                int s = sources[start + idx];
                if (dis[s] == -1) {
                    dis[s] = lev;
                    active.push_back(s);
                    touched.push_back(s);
                } else if (dis[s] == lev) {
                    // already reached with the same remaining distance, already in active
                } else {
                    // dis[s] > lev : another source reached s with leftover > d[s] -> impossible
                    printf("0\n");
                    return 0;
                }
            }
            if (active.empty()) continue;
            if (lev == 1) {
                // distribute bits to neighbors with remaining 0
                for (size_t qi = 0; qi < active.size(); qi++) {
                    int u = active[qi];
                    const unsigned long long *bu = &bs[(size_t)u * words];
                    for (int e = headv[u]; e != -1; e = nxtv[e]) {
                        int v = tov[e];
                        if (dis[v] == -1) {
                            dis[v] = 0;
                            touched.push_back(v);
                            unsigned long long *bv = &bs[(size_t)v * words];
                            for (int w = 0; w < words; w++) bv[w] |= bu[w];
                        } else if (dis[v] == 0) {
                            unsigned long long *bv = &bs[(size_t)v * words];
                            for (int w = 0; w < words; w++) bv[w] |= bu[w];
                        }
                    }
                }
                active.clear();
            } else {
                nextActive.clear();
                for (size_t qi = 0; qi < active.size(); qi++) {
                    int u = active[qi];
                    const unsigned long long *bu = &bs[(size_t)u * words];
                    for (int e = headv[u]; e != -1; e = nxtv[e]) {
                        int v = tov[e];
                        if (dis[v] == -1) {
                            dis[v] = lev - 1;
                            touched.push_back(v);
                            unsigned long long *bv = &bs[(size_t)v * words];
                            for (int w = 0; w < words; w++) bv[w] |= bu[w];
                            nextActive.push_back(v);
                        } else if (dis[v] == lev - 1) {
                            unsigned long long *bv = &bs[(size_t)v * words];
                            for (int w = 0; w < words; w++) bv[w] |= bu[w];
                        }
                    }
                }
                active.swap(nextActive);
            }
        }
        // collect results for this block
        for (size_t i = 0; i < touched.size(); i++) {
            int v = touched[i];
            if (dis[v] > 0) bad[v] = 1;
            else if (dis[v] == 0) {
                const unsigned long long *bv = &bs[(size_t)v * words];
                int c = 0;
                for (int w = 0; w < words; w++) c += popcount64(bv[w]);
                cnt[v] += c;
            }
        }
    }
    vector<int> ans;
    for (int i = 1; i <= n; i++) {
        if (!bad[i] && cnt[i] == tot) ans.push_back(i);
    }
    printf("%d\n", (int)ans.size());
    for (size_t i = 0; i < ans.size(); i++) printf("%d%c", ans[i], i + 1 == ans.size() ? '\n' : ' ');
    return 0;
}
