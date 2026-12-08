// UOJ 626 图函数 —— 快版 v2：邻接按目标标号降序 + bitset 桶定位
#include <cstdio>
#include <cstring>
#include <vector>
#include <string>
#include <algorithm>

const int MAXN = 1005;
const int MAXM = 200005;

int n, m;
int ex[MAXM], ey[MAXM];
// 前向 CSR
int fstart[MAXN + 1], fto[MAXM], fw[MAXM];
// 反向 CSR
int rstart[MAXN + 1], rto[MAXM], rw[MAXM];

int best1[MAXN], best2[MAXN];
std::vector<int> bucket[MAXM + 2];
unsigned long long bits[(MAXM + 2 + 63) / 64 + 2];
int nwords;
long long cntB[MAXM + 3];

static inline void bitset_set(int b) { bits[b >> 6] |= 1ULL << (b & 63); }
// 找到 <= cur 的最大非空阈值（cur 单调下降）
static inline int find_max(int cur) {
    int w = cur >> 6;
    unsigned long long mask = bits[w];
    if ((cur & 63) != 63) mask &= (1ULL << ((cur & 63) + 1)) - 1;
    while (true) {
        if (mask) {
            int top = 63 - __builtin_clzll(mask);
            int b = (w << 6) + top;
            return b <= cur ? b : -1;
        }
        if (w == 0) return -1;
        --w; mask = bits[w];
    }
}

void dijk(int src, int *best, bool fwd) {
    best[src] = m + 1;
    bucket[m + 1].push_back(src);
    bitset_set(m + 1);
    int cur = m + 1;
    while (true) {
        while (!bucket[cur].empty()) {
            int u = bucket[cur].back(); bucket[cur].pop_back();
            if (best[u] != cur) continue;
            const int *st = fwd ? fstart : rstart;
            const int *to = fwd ? fto : rto;
            const int *wt = fwd ? fw : rw;
            for (int e = st[u - 1], en = st[u]; e < en; ++e) {
                int w = to[e];
                if (w < src) break;          // 已按目标降序，后续更小
                int cand = wt[e] < cur ? wt[e] : cur;
                if (cand > best[w]) { best[w] = cand; bucket[cand].push_back(w); bitset_set(cand); }
            }
        }
        bits[cur >> 6] &= ~(1ULL << (cur & 63));
        int nxt = find_max(cur);
        if (nxt < 0) break;
        cur = nxt;
    }
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 1;
    for (int j = 1; j <= m; j++) scanf("%d %d", &ex[j], &ey[j]);
    // 前向：按 (源, 目标降序)
    {
        std::vector<std::pair<int, int> > v[MAXN + 1];
        for (int j = 1; j <= m; j++) v[ex[j]].push_back(std::make_pair(ey[j], j));
        int t = 0; fstart[0] = 0;
        for (int u = 1; u <= n; u++) {
            std::sort(v[u].begin(), v[u].end(), [](const std::pair<int,int>&A, const std::pair<int,int>&B){ return A.first > B.first; });
            for (size_t k = 0; k < v[u].size(); k++) { fto[t] = v[u][k].first; fw[t] = v[u][k].second; ++t; }
            fstart[u] = t;
        }
    }
    // 反向：边 w->u 存成 u 的逆邻接，目标为 w
    {
        std::vector<std::pair<int, int> > v[MAXN + 1];
        for (int j = 1; j <= m; j++) v[ey[j]].push_back(std::make_pair(ex[j], j));
        int t = 0; rstart[0] = 0;
        for (int u = 1; u <= n; u++) {
            std::sort(v[u].begin(), v[u].end(), [](const std::pair<int,int>&A, const std::pair<int,int>&B){ return A.first > B.first; });
            for (size_t k = 0; k < v[u].size(); k++) { rto[t] = v[u][k].first; rw[t] = v[u][k].second; ++t; }
            rstart[u] = t;
        }
    }
    for (int v = 1; v <= n; v++) {
        memset(best1, 0, sizeof(int) * (n + 1));
        memset(best2, 0, sizeof(int) * (n + 1));
        dijk(v, best1, true);
        dijk(v, best2, false);
        for (int u = v; u <= n; u++) {
            int B = best1[u] < best2[u] ? best1[u] : best2[u];
            if (B > 0) cntB[B]++;
        }
    }
    long long run = 0; static long long ans[MAXM + 2];
    for (int i = m; i >= 0; i--) { run += cntB[i + 1]; ans[i] = run; }
    for (int i = 0; i <= m; i++) printf("%lld%c", ans[i], i == m ? '\n' : ' ');
    return 0;
}
