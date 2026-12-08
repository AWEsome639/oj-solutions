// UOJ #393 【NOI2018】归程  —— 标准 IO, 需要 main()
// 做法: Dijkstra(全部边, 从 1 出发) + Kruskal 重构树(按海拔 a 降序合并)
//   · 车只能走 a > p 的边 => 从 v 出发可达点集 = 重构树上 v 的某个祖先的子树
//   · 该子树内 dist[] 的最小值即答案
//   · 倍增爬祖先找 val > p 的最高祖先 (叶子 val = +INF)
#include <cstdio>
#include <cstddef>
#include <cstring>
#include <cstdlib>
#include <algorithm>
#include <utility>
#include <vector>
#include <queue>
using namespace std;
typedef long long ll;

static const size_t BUFSZ = 1 << 22;
static char ibuf[BUFSZ];
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = fread(ibuf, 1, BUFSZ, stdin); ipos = 0; if (!ilen) return -1; }
    return (int)(unsigned char)ibuf[ipos++];
}
static inline bool readInt(ll &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    ll x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    out = neg ? -x : x;
    return true;
}

static const ll INF = (ll)4e18;
static const ll LEAFVAL = 4000000000LL; // > 10^9, 叶子的"海拔" = 永不积水

struct QEdge { int u, v; ll l, a; };

// DSU
static vector<int> dsu;
static int findr(int x) { while (dsu[x] != x) { dsu[x] = dsu[dsu[x]]; x = dsu[x]; } return x; }

int main() {
    ll Tll;
    if (!readInt(Tll)) return 0;
    int T = (int)Tll;

    vector<QEdge> es;
    vector<int> head, nxt, to, wt;
    vector<ll> dist;
    vector<char> done;
    // 重构树
    vector<ll> val, md;
    vector<int> lc, rc, par;
    vector<int> up; // flat [LOG][tot+1]
    static char obuf[1 << 21];
    size_t on = 0;

    while (T--) {
        ll nl, ml;
        if (!readInt(nl)) return 0;
        readInt(ml);
        int n = (int)nl, m = (int)ml;

        // ---------- 读边 + 建图 ----------
        es.resize(m);
        head.assign(n + 1, -1);
        nxt.assign(2 * (size_t)m, -1);
        to.assign(2 * (size_t)m, 0);
        wt.assign(2 * (size_t)m, 0);
        int ec = 0;
        for (int i = 0; i < m; i++) {
            ll u, v, l, a;
            readInt(u); readInt(v); readInt(l); readInt(a);
            es[i].u = (int)u; es[i].v = (int)v; es[i].l = l; es[i].a = a;
            to[ec] = (int)v; wt[ec] = (int)l; nxt[ec] = head[(int)u]; head[(int)u] = ec++;
            to[ec] = (int)u; wt[ec] = (int)l; nxt[ec] = head[(int)v]; head[(int)v] = ec++;
        }

        // ---------- Dijkstra from 1 ----------
        dist.assign(n + 1, INF);
        done.assign(n + 1, 0);
        priority_queue<pair<ll,int>, vector<pair<ll,int> >, greater<pair<ll,int> > > pq;
        dist[1] = 0;
        pq.push(make_pair(0LL, 1));
        while (!pq.empty()) {
            pair<ll,int> cur = pq.top(); pq.pop();
            int u = cur.second;
            if (done[u]) continue;
            done[u] = 1;
            ll du = cur.first;
            for (int e = head[u]; e != -1; e = nxt[e]) {
                int w = to[e];
                ll nd = du + (ll)wt[e];
                if (nd < dist[w]) { dist[w] = nd; pq.push(make_pair(nd, w)); }
            }
        }

        // ---------- Kruskal 重构树 (按 a 降序) ----------
        int tot = n;
        int cap = 2 * n + 2;
        val.assign(cap, LEAFVAL);
        md.assign(cap, INF);
        lc.assign(cap, 0);
        rc.assign(cap, 0);
        par.assign(cap, 0);
        for (int i = 1; i <= n; i++) md[i] = dist[i];
        val[0] = 0; // 0 号哨兵: 0 > p 恒假 (p>=0)

        {
            // 按 a 降序排序边(用索引，避免搬大结构)
            vector<int> idx(m);
            for (int i = 0; i < m; i++) idx[i] = i;
            QEdge *ep = es.data();
            sort(idx.begin(), idx.end(), [ep](int x, int y) { return ep[x].a > ep[y].a; });

            dsu.assign(cap, 0);              // 重构树节点数可达 2n-1, 不能只开 n+1
            for (int i = 1; i <= n; i++) dsu[i] = i;

            for (int t = 0; t < m; t++) {
                const QEdge &e = es[idx[t]];
                int ru = findr(e.u), rv = findr(e.v);
                if (ru == rv) continue;
                int nd = ++tot;                    // 新内部节点
                val[nd] = e.a;
                lc[nd] = ru; rc[nd] = rv;
                md[nd] = min(md[ru], md[rv]);
                par[ru] = nd; par[rv] = nd;
                dsu[ru] = nd; dsu[rv] = nd; dsu[nd] = nd; // DSU 指向新根
            }
        }
        int root = tot;

        // ---------- 倍增 ----------
        int LOG = 1;
        while ((1 << LOG) <= tot) LOG++;
        LOG++;                        // 留余量, 保证 2^(LOG-1) >= tot
        {
            size_t sz = (size_t)(tot + 1);
            up.assign((size_t)LOG * sz, 0);
            for (int i = 1; i <= tot; i++) up[i] = par[i];            // level 0
            for (int k = 1; k < LOG; k++) {
                const int *prev = &up[(size_t)(k - 1) * sz];
                int *curk = &up[(size_t)k * sz];
                for (int i = 1; i <= tot; i++) curk[i] = prev[prev[i]];
            }
        }

        // ---------- 查询 ----------
        ll Q, K, S;
        readInt(Q); readInt(K); readInt(S);
        ll lastans = 0;
        ll Smask = S + 1;
        ll vmask = n;
        for (ll qi = 0; qi < Q; qi++) {
            ll v0, p0;
            readInt(v0); readInt(p0);
            ll v = (v0 + K * lastans - 1) % vmask + 1;
            ll p = (p0 + K * lastans) % Smask;
            // 找 val > p 的最高祖先 (叶子 val = LEAFVAL 恒 > p)
            int x = (int)v;
            for (int k = LOG - 1; k >= 0; k--) {
                int y = up[(size_t)k * (size_t)(tot + 1) + x];
                if (y != 0 && val[y] > p) x = y;
            }
            lastans = md[x];                       // 可能 > 2^31, 必须 ll
            char tmp[24];
            int tn = 0;
            ll z = lastans;
            if (z == 0) tmp[tn++] = '0';
            while (z > 0) { tmp[tn++] = (char)('0' + (int)(z % 10)); z /= 10; }
            while (tn > 0) obuf[on++] = tmp[--tn];
            obuf[on++] = '\n';
            if (on > (1 << 20)) { fwrite(obuf, 1, on, stdout); on = 0; }
        }
        (void)root;
    if (on) { fwrite(obuf, 1, on, stdout); on = 0; }
    }
    return 0;
}
