// UOJ #87  mx的仙人掌
// 仙人掌最短路 + 每次询问 k 个点两两最短路最大值 (可重点 -> 答案 0)
// 做法: 圆方树(块-割树) + 虚树 + 环上直径合并(单调队列/双指针)
// n, tot <= 3e5, 边权 <= 2^31-1  => 距离用 long long
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <cstdint>
#include <algorithm>
#include <vector>
#include <string>
#include <utility>
#include <deque>

using namespace std;
typedef long long ll;

static const ll NEG = -(ll)4e18;

/* ---------------- 快速读入 ---------------- */
static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return -1;
    ll x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return (int)x;
}
static inline ll readLL() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return 0;
    ll x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
/* ---------------- 快速输出 ---------------- */
static char obuf[1 << 16];
static int opos = 0;
static inline void oflush() {
    if (opos) { fwrite(obuf, 1, opos, stdout); opos = 0; }
}
static inline void oputc(char c) {
    if (opos == (int)sizeof(obuf)) oflush();
    obuf[opos++] = c;
}
static inline void outLL(ll x) {
    if (x == 0) { oputc('0'); return; }
    char t[24]; int k = 0;
    while (x > 0) { t[k++] = (char)('0' + (int)(x % 10)); x /= 10; }
    while (k) oputc(t[--k]);
}

/* ---------------- 原图 (链式前向星, 边成对: 2i / 2i^1) ---------------- */
int n, m;
vector<int> ghead, gto, gnxt;
vector<ll> gw;

static inline void addEdge(int u, int v, ll w) {
    gto.push_back(v); gw.push_back(w); gnxt.push_back(ghead[u]);
    ghead[u] = (int)gto.size() - 1;
}

/* ---------------- 圆方树全局 ---------------- */
int N;                       // 圆方树点数 (1..n 圆点, n+1.. 方点)
vector<int> prs;             // 圆方树上父亲
vector<ll>  wrs;             // 圆方树边权 (到父亲)
vector<ll>  ds;              // 到根的最短路
vector<int> dep2, tin2, sz2, ord2;
vector<ll>  cycLen;          // 方点: 环长
vector<ll>  cycPos;          // 圆点: 在所属环上的位置(相对环顶)
vector<int> isSq;
int LOGV;
vector<vector<int> > up;

static inline int jump_up(int u, int tgtDep) {  // 走到深度 tgtDep 的祖先
    for (int k = LOGV - 1; k >= 0; --k) {
        int a = up[k][u];
        if (a && dep2[a] >= tgtDep) u = a;
    }
    return u;
}
static inline int lca(int a, int b) {
    if (dep2[a] < dep2[b]) { int t = a; a = b; b = t; }
    for (int k = LOGV - 1; k >= 0; --k) {
        int x = up[k][a];
        if (x && dep2[x] >= dep2[b]) a = x;
    }
    if (a == b) return a;
    for (int k = LOGV - 1; k >= 0; --k) {
        if (up[k][a] != up[k][b]) { a = up[k][a]; b = up[k][b]; }
    }
    return prs[a];
}
static inline bool isAnc(int a, int b) {        // a 是 b 的祖先(含自身)
    if (a == 0) return true;
    return tin2[a] <= tin2[b] && tin2[b] < tin2[a] + sz2[a];
}

int main() {
    n = readInt(); m = readInt();
    if (n <= 0) {                  // 退化(题面保证 n>=1, 仅防御)
        int Q = readInt();
        for (int q = 0; q < Q; ++q) { int c = readInt(); for (int i = 0; i < c; ++i) readInt(); outLL(0); oputc('\n'); }
        oflush(); return 0;
    }
    ghead.assign(n + 1, -1);
    gto.reserve(2 * (size_t)m + 4); gnxt.reserve(2 * (size_t)m + 4); gw.reserve(2 * (size_t)m + 4);
    for (int i = 0; i < m; ++i) {
        int v = readInt(), u = readInt(); ll w = readLL();
        addEdge(v, u, w);
        addEdge(u, v, w);
    }

    /* ---------- 1. 迭代 DFS: 父子/前序/逆后序 ---------- */
    vector<int> par(n + 1, 0), parE(n + 1, -1), tin(n + 1, 0), ssz(n + 1, 1), itp(n + 1);
    vector<char> vis(n + 1, 0);
    vector<ll> parW(n + 1, 0);
    vector<int> post; post.reserve(n);
    vector<int> backE; backE.reserve(n);
    int timer = 0;
    for (int i = 1; i <= n; ++i) itp[i] = ghead[i];
    vector<int> stk; stk.reserve(n);
    for (int s = 1; s <= n; ++s) {
        if (vis[s]) continue;
        vis[s] = 1; tin[s] = timer++; stk.push_back(s);
        while (!stk.empty()) {
            int u = stk.back();
            int e = itp[u];
            while (e != -1 && e == (parE[u] ^ 1)) e = gnxt[e];
            if (e == -1) { post.push_back(u); stk.pop_back(); continue; }
            itp[u] = gnxt[e];
            int v = gto[e];
            if (!vis[v]) {
                vis[v] = 1; par[v] = u; parE[v] = e; parW[v] = gw[e];
                tin[v] = timer++; stk.push_back(v);
            } else {
                if (tin[v] < tin[u]) backE.push_back(e);   // 反向边(指向祖先)
            }
        }
    }
    for (size_t i = 0; i < post.size(); ++i) { int u = post[i]; if (par[u]) ssz[par[u]] += ssz[u]; }

    /* ---------- 2. 每条返祖边定义一个环 ---------- */
    vector<int> cycId(n + 1, -1);
    cycPos.assign(n + 1, 0);
    vector<ll>  cycLenV;
    vector<int> cycTopV;
    for (size_t i = 0; i < backE.size(); ++i) {
        int e = backE[i];
        int u = gto[e ^ 1], v = gto[e];     // u 深, v 浅(祖先)
        ll wback = gw[e];
        ll total = 0;
        for (int x = u; x != v && x != 0; x = par[x]) total += parW[x];
        int cid = (int)cycLenV.size();
        cycLenV.push_back(total + wback);
        cycTopV.push_back(v);
        ll cur = total;
        for (int x = u; x != v && x != 0; x = par[x]) {
            cycId[x] = cid; cycPos[x] = cur;
            cur -= parW[x];
        }
    }

    /* ---------- 3. 建圆方树 ---------- */
    int NC = (int)cycLenV.size();
    N = n + NC;
    prs.assign(N + 1, 0); wrs.assign(N + 1, 0);
    cycLen.assign(N + 1, 0); isSq.assign(N + 1, 0);
    for (int c = 0; c < NC; ++c) {
        int S = n + 1 + c;
        prs[S] = cycTopV[c]; wrs[S] = 0;
        cycLen[S] = cycLenV[c]; isSq[S] = 1;
    }
    for (int x = 1; x <= n; ++x) {
        if (cycId[x] >= 0) {
            int cid = cycId[x];
            prs[x] = n + 1 + cid;
            ll p = cycPos[x], L = cycLenV[cid];
            wrs[x] = (p < L - p) ? p : (L - p);
        } else if (par[x]) {
            prs[x] = par[x]; wrs[x] = parW[x];
        }
    }
    /* 孩子链表 */
    vector<int> chead(N + 1, -1), cnext(N + 1, -1);
    for (int x = 2; x <= N; ++x) if (prs[x]) { cnext[x] = chead[prs[x]]; chead[prs[x]] = x; }

    /* ---------- 4. 圆方树 DFS: tin/size/ds/dep + 倍增表 ---------- */
    tin2.assign(N + 1, 0); sz2.assign(N + 1, 1); dep2.assign(N + 1, 0);
    ds.assign(N + 1, 0); ord2.reserve(N);
    int t2 = 0;
    vector<int> st2; st2.reserve(N);
    st2.push_back(1);
    while (!st2.empty()) {
        int u = st2.back(); st2.pop_back();
        tin2[u] = t2++; ord2.push_back(u);
        for (int c = chead[u]; c != -1; c = cnext[c]) {
            ds[c] = ds[u] + wrs[c]; dep2[c] = dep2[u] + 1;
            st2.push_back(c);
        }
    }
    sz2.assign(N + 1, 1);
    for (int i = (int)ord2.size() - 1; i >= 0; --i) { int u = ord2[i]; if (prs[u]) sz2[prs[u]] += sz2[u]; }
    dep2[0] = -1;   // 哨兵深度, 防止跳过头
    LOGV = 1; while ((1 << LOGV) <= N + 1) ++LOGV;
    up.assign(LOGV, vector<int>(N + 1, 0));
    for (int u = 1; u <= N; ++u) up[0][u] = prs[u];
    for (int k = 1; k < LOGV; ++k) {
        vector<int> &A = up[k], &B = up[k - 1];
        for (int u = 1; u <= N; ++u) A[u] = B[B[u]];
    }

    /* ---------- 5. 逐询问: 虚树 + 环合并 ---------- */
    int Q = readInt();
    if (Q < 0) Q = 0;
    vector<int> mark(n + 1, 0);
    int stamp = 0;
    vector<int> pts, vt, stq, par2, cstart, ch;
    vector<ll>  down, best;
    vector<pair<ll, ll> > ent;            // (pos, D) 环上孩子
    vector<int> cmp;                      // pts 按 tin2 排序的比较器用
    for (int q = 0; q < Q; ++q) {
        int cnt = readInt();
        if (cnt < 0) cnt = 0;
        ++stamp;
        pts.clear();
        for (int i = 0; i < cnt; ++i) {
            int x = readInt();
            if (x >= 1 && x <= n && mark[x] != stamp) { mark[x] = stamp; pts.push_back(x); }
        }
        if ((int)pts.size() <= 1) { outLL(0); oputc('\n'); continue; }
        sort(pts.begin(), pts.end(), [](int a, int b) { return tin2[a] < tin2[b]; });
        int kk = (int)pts.size();
        vt = pts;
        for (int i = 0; i + 1 < kk; ++i) vt.push_back(lca(pts[i], pts[i + 1]));
        sort(vt.begin(), vt.end(), [](int a, int b) { return tin2[a] < tin2[b]; });
        vt.erase(unique(vt.begin(), vt.end()), vt.end());
        int sz = (int)vt.size();

        par2.assign(sz, -1); stq.clear();
        for (int i = 0; i < sz; ++i) {
            while (!stq.empty() && !isAnc(vt[stq.back()], vt[i])) stq.pop_back();
            par2[i] = stq.empty() ? -1 : stq.back();
            stq.push_back(i);
        }
        cstart.assign(sz + 1, 0);
        for (int i = 1; i < sz; ++i) if (par2[i] >= 0) cstart[par2[i] + 1]++;
        for (int i = 0; i < sz; ++i) cstart[i + 1] += cstart[i];
        ch.assign(sz > 0 ? sz - 1 : 0, 0);
        {
            vector<int> ptr(cstart.begin(), cstart.end() - 1);
            for (int i = 1; i < sz; ++i) { int p = par2[i]; if (p >= 0) ch[ptr[p]++] = i; }
        }
        down.assign(sz, NEG); best.assign(sz, 0);
        for (int i = sz - 1; i >= 0; --i) {
            int u = vt[i];
            int lo = cstart[i], hi = cstart[i + 1];
            if (u <= n) {                                   // 圆点
                ll dn = (mark[u] == stamp) ? 0 : NEG;
                ll bs = 0;
                for (int jj = lo; jj < hi; ++jj) {
                    int j = ch[jj];
                    ll dj = down[j];
                    if (dj >= 0) {
                        ll cur = dj + (ds[vt[j]] - ds[u]);
                        if (dn >= 0) { ll cand = dn + cur; if (cand > bs) bs = cand; }
                        if (cur > dn) dn = cur;
                    }
                    if (best[j] > bs) bs = best[j];
                }
                down[i] = dn; best[i] = bs;
            } else {                                        // 方点
                ll dn = NEG, bs = 0;
                ent.clear();
                for (int jj = lo; jj < hi; ++jj) {
                    int j = ch[jj];
                    if (best[j] > bs) bs = best[j];
                    ll dj = down[j];
                    if (dj >= 0) {
                        int vj = vt[j];
                        int c = jump_up(vj, dep2[u] + 1);    // u 的该孩子在环上的圆点
                        ll D = (ds[vj] - ds[c]) + dj;
                        ent.push_back(make_pair(cycPos[c], D));
                        ll cand = D + (ds[c] - ds[u]);       // 到环顶(方点)的距离
                        if (cand > dn) dn = cand;
                    }
                }
                int t = (int)ent.size();
                if (t >= 2) {
                    sort(ent.begin(), ent.end());
                    ll L = cycLen[u];
                    int t2n = 2 * t;
                    deque<int> dq;
                    for (int j = 0; j < t2n; ++j) {
                        if (j > 0) {
                            int a = j - 1;
                            ll va = ent[a % t].second - (ent[a % t].first + (a >= t ? L : 0));
                            while (!dq.empty()) {
                                int b = dq.back();
                                ll vb = ent[b % t].second - (ent[b % t].first + (b >= t ? L : 0));
                                if (vb <= va) dq.pop_back(); else break;
                            }
                            dq.push_back(a);
                        }
                        ll pj = ent[j % t].first + (j >= t ? L : 0);
                        while (!dq.empty()) {
                            int b = dq.front();
                            ll pb = ent[b % t].first + (b >= t ? L : 0);
                            if (2 * (pj - pb) > L) dq.pop_front(); else break;
                        }
                        if (!dq.empty()) {
                            int b = dq.front();
                            ll pb = ent[b % t].first + (b >= t ? L : 0);
                            ll vb = ent[b % t].second - pb;
                            ll cand = (ent[j % t].second + pj) + vb;
                            if (cand > bs) bs = cand;
                        }
                    }
                }
                down[i] = dn; best[i] = bs;
            }
        }
        outLL(best[0]); oputc('\n');
    }
    oflush();
    return 0;
}
