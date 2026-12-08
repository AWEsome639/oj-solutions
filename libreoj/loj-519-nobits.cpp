// LOJ 519 「LibreOJ β Round #2」数学上来先打表
// 操作 2（回到第 x 次操作后）把 m 次操作连成一棵"版本树"：节点 i = 第 i 次操作后的状态。
// 在版本树上离线 DFS，用可回滚并查集维护连通性；每个连通块维护其点权集合：
//   块大小 < B  -> 循环双向链表（查询时取出做 nth_element）
//   块大小 >= B -> 权值 bitset（W 个字，合并时置位/按位或并记录回滚）
// 合并代价 O(min(|A|,|B|)) 或 O(W)；查询 O(B) / O(W)。
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <iostream>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

static char *ibuf, *ip, *iendp;
static char obuf[1 << 22], *op = obuf;
static inline void oflush() { if (op != obuf) { fwrite(obuf, 1, op - obuf, stdout); op = obuf; } }
static inline ll readInt() {
    while (ip < iendp && (*ip < '0' || *ip > '9') && *ip != '-') ++ip;
    int sgn = 1;
    if (ip < iendp && *ip == '-') { sgn = -1; ++ip; }
    ll x = 0;
    while (ip < iendp && *ip >= '0' && *ip <= '9') { x = x * 10 + (*ip - '0'); ++ip; }
    return x * sgn;
}
static inline void wInt(ll x) {
    if (op - obuf > (1 << 22) - 64) oflush();
    if (x < 0) { *op++ = '-'; x = -x; }
    char t[24]; int k = 0;
    do { t[k++] = char('0' + x % 10); x /= 10; } while (x);
    while (k) *op++ = t[--k];
    *op++ = '\n';
}

enum { A_PAR = 0, A_SZ = 1, A_TYP = 2, A_HEAD = 3, A_NXT = 4, A_PRV = 5, A_BIDX = 6 };

int main() {
    ibuf = (char *)malloc(1 << 23);
    iendp = ibuf + fread(ibuf, 1, 1 << 23, stdin);
    ip = ibuf;
    int n = (int)readInt(), m = (int)readInt();
    vector<int> w(n + 1);
    for (int i = 1; i <= n; i++) w[i] = (int)readInt();

    vector<int> sv(w.begin() + 1, w.end());
    sort(sv.begin(), sv.end());
    sv.erase(unique(sv.begin(), sv.end()), sv.end());
    int K = (int)sv.size();
    vector<int> rankv(n + 1);
    for (int i = 1; i <= n; i++) rankv[i] = (int)(lower_bound(sv.begin(), sv.end(), w[i]) - sv.begin());

    vector<int> parent(m + 1, -1), kind(m + 1, 0), opx(m + 1, 0), opy(m + 1, 0), qv(m + 1, 0), qk(m + 1, 0);
    for (int i = 1; i <= m; i++) {
        int t = (int)readInt();
        if (t == 1) { int x = (int)readInt(), y = (int)readInt(); kind[i] = 1; opx[i] = x; opy[i] = y; parent[i] = i - 1; }
        else if (t == 2) { int x = (int)readInt(); kind[i] = 2; parent[i] = x; }
        else { int x = (int)readInt(), y = (int)readInt(); kind[i] = 3; qv[i] = x; qk[i] = y; parent[i] = i - 1; }
    }

    int N = m + 1;   // 节点 0..m
    // 子节点 CSR
    vector<int> cbeg(N + 1, 0);
    for (int i = 1; i <= m; i++) cbeg[parent[i]]++;
    {
        int sm = 0;
        for (int i = 0; i < N; i++) { int c = cbeg[i]; cbeg[i] = sm; sm += c; }
        cbeg[N] = sm;
    }
    vector<int> children(cbeg[N]);
    {
        vector<int> pos(cbeg.begin(), cbeg.end() - 1);
        for (int i = 1; i <= m; i++) children[pos[parent[i]]++] = i;
    }

    // Euler 事件（enter / exit）
    vector<pair<int, int>> ev;
    ev.reserve(2 * (size_t)N);
    {
        vector<pair<int, int>> s2;   // (node, childPtr)
        s2.push_back({0, cbeg[0]});
        ev.push_back({0, 0});
        while (!s2.empty()) {
            int v = s2.back().first;
            int ci = s2.back().second;
            if (ci < cbeg[v + 1]) {
                s2.back().second = ci + 1;
                int u = children[ci];
                ev.push_back({u, 0});
                s2.push_back({u, cbeg[u]});
            } else {
                ev.push_back({v, 1});
                s2.pop_back();
            }
        }
    }

    // ---------- 可回滚并查集 + 权值结构 ----------
    const int B = 256;
    int W = (K + 63) / 64;
    if (W < 1) W = 1;
    vector<int> par(n + 1), sz(n + 1), typ(n + 1, 0), head(n + 1), bidx(n + 1, -1);
    vector<int> nxt(n + 1), prv(n + 1);
    for (int i = 1; i <= n; i++) { par[i] = i; sz[i] = 1; head[i] = i; nxt[i] = i; prv[i] = i; }
    vector<ull> bits;
    {
        size_t cap = (size_t)(n / B + 64) * (size_t)W;
        bits.assign(cap, 0ULL);
    }
    int poolCur = 0;

    struct URec { int a, idx, oldv; };
    struct WRec { int idx; ull oldv; };
    vector<URec> ulog;
    vector<WRec> wlog;
    ulog.reserve(1 << 16);
    wlog.reserve(1 << 16);

    auto setArr = [&](int a, int idx, int val) {
        int *p = nullptr;
        switch (a) {
            case A_PAR: p = &par[idx]; break;
            case A_SZ: p = &sz[idx]; break;
            case A_TYP: p = &typ[idx]; break;
            case A_HEAD: p = &head[idx]; break;
            case A_NXT: p = &nxt[idx]; break;
            case A_PRV: p = &prv[idx]; break;
            default: p = &bidx[idx]; break;
        }
        if (*p != val) { ulog.push_back({a, idx, *p}); *p = val; }
    };
    auto findRoot = [&](int x) { while (par[x] != x) x = par[x]; return x; };

    vector<int> scratch(B + 4);
    auto allocBlock = [&]() -> int {
        int blk = poolCur++;
        size_t need = ((size_t)blk + 1) * (size_t)W;
        if (bits.size() < need) bits.resize(need + (size_t)W, 0ULL);
        else memset(&bits[(size_t)blk * W], 0, sizeof(ull) * (size_t)W);
        return blk;
    };
    auto selectKth = [&](int blk, int k) -> int {
        const ull *base = &bits[(size_t)blk * W];
        for (int wd = 0; wd < W; wd++) {
            int c = __builtin_popcountll(base[wd]);
            if (k > c) { k -= c; continue; }
            ull x = base[wd];
            while (true) {
                int b = __builtin_ctzll(x);
                if (k == 1) return wd * 64 + b;
                k--;
                x &= x - 1;
            }
        }
        return -1;
    };

    vector<int> markU(N, 0), markW(N, 0), markP(N, 0);
    vector<int> ansAt(m + 1, 0);

    for (size_t ei = 0; ei < ev.size(); ei++) {
        int v = ev[ei].first;
        if (ev[ei].second == 0) {
            markU[v] = (int)ulog.size();
            markW[v] = (int)wlog.size();
            markP[v] = poolCur;
            if (kind[v] == 1) {
                int x = opx[v], y = opy[v];
                int rx = findRoot(x), ry = findRoot(y);
                if (rx != ry) {
                    if (sz[rx] > sz[ry]) swap(rx, ry);
                    int sA = sz[rx], sB = sz[ry];
                    if (typ[rx] == 0 && typ[ry] == 0) {
                        if (sA + sB < B) {
                            int a = head[rx], b = head[ry];
                            int an = nxt[a], bn = nxt[b];
                            setArr(A_NXT, a, bn); setArr(A_PRV, bn, a);
                            setArr(A_NXT, b, an); setArr(A_PRV, an, b);
                            setArr(A_HEAD, ry, a);
                            setArr(A_PAR, rx, ry);
                            setArr(A_SZ, ry, sA + sB);
                        } else {
                            int blk = allocBlock();
                            ull *bb = &bits[(size_t)blk * W];
                            int vv = head[rx];
                            for (int c = 0; c < sA; c++) { bb[rankv[vv] >> 6] |= (1ULL << (rankv[vv] & 63)); vv = nxt[vv]; }
                            vv = head[ry];
                            for (int c = 0; c < sB; c++) { bb[rankv[vv] >> 6] |= (1ULL << (rankv[vv] & 63)); vv = nxt[vv]; }
                            setArr(A_TYP, ry, 1);
                            setArr(A_BIDX, ry, blk);
                            setArr(A_PAR, rx, ry);
                            setArr(A_SZ, ry, sA + sB);
                        }
                    } else if (typ[rx] == 0 && typ[ry] == 1) {
                        int blk = bidx[ry];
                        ull *bb = &bits[(size_t)blk * W];
                        int vv = head[rx];
                        for (int c = 0; c < sA; c++) {
                            int r = rankv[vv];
                            size_t idx = (size_t)blk * W + (r >> 6);
                            ull nv = bb[r >> 6] | (1ULL << (r & 63));
                            if (nv != bb[r >> 6]) { wlog.push_back({(int)idx, bb[r >> 6]}); bb[r >> 6] = nv; }
                            vv = nxt[vv];
                        }
                        setArr(A_PAR, rx, ry);
                        setArr(A_SZ, ry, sA + sB);
                    } else {
                        int bl = bidx[ry], bs = bidx[rx];
                        ull *dl = &bits[(size_t)bl * W];
                        const ull *ds = &bits[(size_t)bs * W];
                        for (int wd = 0; wd < W; wd++) {
                            ull add = ds[wd] & ~dl[wd];
                            if (add) { wlog.push_back({(int)((size_t)bl * W + wd), dl[wd]}); dl[wd] |= add; }
                        }
                        setArr(A_PAR, rx, ry);
                        setArr(A_SZ, ry, sA + sB);
                    }
                }
            } else if (kind[v] == 3) {
                int x = qv[v], k = qk[v];
                int r = findRoot(x);
                if (k <= 0 || k > sz[r]) ansAt[v] = -1;
                else if (typ[r] == 0) {
                    int cnt = 0, vv = head[r];
                    int tot = sz[r];
                    for (; cnt < tot; cnt++) { scratch[cnt] = rankv[vv]; vv = nxt[vv]; }
                    nth_element(scratch.begin(), scratch.begin() + (k - 1), scratch.begin() + cnt);
                    ansAt[v] = sv[scratch[k - 1]];
                } else {
                    int rk = selectKth(bidx[r], k);
                    ansAt[v] = (rk < 0 ? -1 : sv[rk]);
                }
            }
        } else {
            while ((int)wlog.size() > markW[v]) { bits[wlog.back().idx] = wlog.back().oldv; wlog.pop_back(); }
            while ((int)ulog.size() > markU[v]) {
                URec r = ulog.back(); ulog.pop_back();
                switch (r.a) {
                    case A_PAR: par[r.idx] = r.oldv; break;
                    case A_SZ: sz[r.idx] = r.oldv; break;
                    case A_TYP: typ[r.idx] = r.oldv; break;
                    case A_HEAD: head[r.idx] = r.oldv; break;
                    case A_NXT: nxt[r.idx] = r.oldv; break;
                    case A_PRV: prv[r.idx] = r.oldv; break;
                    default: bidx[r.idx] = r.oldv; break;
                }
            }
            poolCur = markP[v];
        }
    }

    for (int i = 1; i <= m; i++) if (kind[i] == 3) wInt(ansAt[i]);
    oflush();
    return 0;
}
