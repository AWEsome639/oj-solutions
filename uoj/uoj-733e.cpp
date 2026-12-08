// UOJ #733 【JOISC2022】复兴计划   (uoj-733e: 性能版，算法/模型与 d 完全一致)
// 模型：answer(X) = 以 |W_e - X| 为边权的 MST 权值  (d 版已用官方样例 + 400 组对拍确证)
// 本版只做「不改语义」的提速：
//   1) 求值粒度从「权值层」降到「单条边」：同层边等距，逐个走与整层走等价，
//      于是用两条按权值排序的边序列双指针归并，省掉每层一份固定开销（本数据每层仅约 1 条边）
//   2) 连通性用 comp[] 直接分量编号 + 小侧重标记（链表拼接），替代 DSU 的 find 循环
//   3) 锚点共享：每个权值间隙的锚点取权值端点 f(w_k)，相邻间隙共用，锚点数 2K → K
//   4) fread 读入 + 手写整数输出；询问已升序时跳过排序；同值询问去重（防御性）
//   5) 每个权值层先做层内 Kruskal 只留生成森林（等价压缩，m 条边 → 森林边）
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static void over(const char *why) { fprintf(stderr, "limit: %s\n", why); abort(); }

// ---------------- 快速输入 ----------------
static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = (int)fread(ibuf, 1, 1 << 20, stdin); ipos = 0; if (ilen <= 0) return -1; }
    return ibuf[ipos++];
}
static inline ll readll() {
    int c = gc(); while (c != '-' && (c < '0' || c > '9')) { if (c < 0) return -1; c = gc(); }
    int neg = 0; if (c == '-') { neg = 1; c = gc(); }
    ll v = 0; while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    return neg ? -v : v;
}

static int N, M, Q;
static vector<unsigned short> lu, lv;   // 压缩后各层的边（扁平）
static vector<ll> lw;                   // 层权值
static vector<int> lb, le;              // 层区间 [lb,le)
static vector<ll> qx;                   // 去重升序询问值
static vector<ll> ans;                  // 对应答案
static int gPos = 1;                    // 当前「权值间隙」的起始边下标（同间隙内共享）

static vector<int> wpad;        // 1..M 实边（按 w 升序），0 / M+1 为 ±INF 哨兵
static vector<unsigned> ppad;   // 打包端点 u | v<<10
static unsigned short comp_[512], csz_[512], chead_[512], ctail_[512];
static short cnext_[512];

// 以 |w-X| 为边权求 MST 权值：从 X 处向两侧按「边的距离」归并（层内边等距，逐个走等价）
// pos = 第一条 w > X 的边的下标（同一权值间隙内所有询问共享，调用方传入）
static inline ll evalX(ll X, int pos) {
    for (int i = 0; i < N; i++) { comp_[i] = (unsigned short)i; csz_[i] = 1; chead_[i] = (unsigned short)i; ctail_[i] = (unsigned short)i; cnext_[i] = -1; }
    const int *W = wpad.data();
    const unsigned *P = ppad.data();
    int i = pos - 1, j = pos, need = N - 1;
    ll tot = 0;
    while (need > 0) {
        ll dl = (ll)X - W[i], dh = (ll)W[j] - X;
        int takeLow = (dl <= dh);
        int e = takeLow ? i : j;
        ll d = takeLow ? dl : dh;
        i -= takeLow; j += 1 - takeLow;
        unsigned pk = P[e];
        int a = (int)(pk & 1023), b = (int)(pk >> 10);
        int ra = comp_[a], rb = comp_[b];
        if (ra == rb) continue;
        if (csz_[ra] < csz_[rb]) { int t = ra; ra = rb; rb = t; }
        for (int x = chead_[rb]; x >= 0; x = cnext_[x]) comp_[x] = ra;
        cnext_[ctail_[ra]] = chead_[rb]; ctail_[ra] = ctail_[rb]; csz_[ra] += csz_[rb];
        tot += d;
        --need;
    }
    return tot;
}

// 段内凹性分治（锚点版）：区间 (aVal, bVal) 两端锚点值已知，其间询问下标 [lo, hi]
// answer 在该区间凹（区间内不含任何 w 的「折点」），故中点落在锚点连线上 ⇒ 整段线性
static void recA(int lo, int hi, ll aVal, ll fa, ll bVal, ll fb) {
    if (lo > hi) return;
    if (lo == hi) { ans[lo] = evalX(qx[lo], gPos); return; }
    int mid = (lo + hi) >> 1;
    ll fm = evalX(qx[mid], gPos);
    ans[mid] = fm;
    __int128 lhs = (__int128)(fm - fa) * (__int128)(bVal - aVal);
    __int128 rhs = (__int128)(fb - fa) * (__int128)(qx[mid] - aVal);
    if (lhs == rhs) {
        for (int i = lo; i <= hi; i++)
            ans[i] = fa + (ll)((__int128)(fb - fa) * (__int128)(qx[i] - aVal) / (__int128)(bVal - aVal));
        return;
    }
    recA(lo, mid - 1, aVal, fa, qx[mid], fm);
    recA(mid + 1, hi, qx[mid], fm, bVal, fb);
}

int main() {
    N = (int)readll(); M = (int)readll();
    if (N < 2 || N > 500) over("N");
    if (M > 100000 || M < N - 1) over("M");
    vector<int> a(M), b(M); vector<ll> w(M);
    for (int i = 0; i < M; i++) {
        a[i] = (int)readll(); b[i] = (int)readll(); w[i] = readll();
        if (a[i] < 1 || b[i] > N || a[i] >= b[i]) over("edge idx");
        if (w[i] < 1 || w[i] > 1000000000LL) over("W");
        a[i]--; b[i]--;
    }
    Q = (int)readll();
    if (Q < 1 || Q > 1000000) over("Q");
    vector<ll> raw(Q);
    int sortedIn = 1;
    for (int i = 0; i < Q; i++) {
        raw[i] = readll();
        if (raw[i] < 1 || raw[i] > 1000000000LL) over("X range");
        if (i && raw[i] <= raw[i - 1]) sortedIn = 0;
    }

    // ---- 按权值分层，每层只留层内生成森林 ----
    vector<int> ord(M);
    for (int i = 0; i < M; i++) ord[i] = i;
    sort(ord.begin(), ord.end(), [&](int x, int y) { return w[x] < w[y]; });
    lu.reserve(M); lv.reserve(M);
    {
        int par[512];
        int i = 0;
        while (i < M) {
            int j = i; ll v = w[ord[i]];
            while (j < M && w[ord[j]] == v) j++;
            for (int t = 0; t < N; t++) par[t] = t;
            lw.push_back(v); lb.push_back((int)lu.size());
            for (int k = i; k < j; k++) {
                int e = ord[k], x = a[e], y = b[e];
                while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
                while (par[y] != y) { par[y] = par[par[y]]; y = par[y]; }
                if (x != y) { par[x] = y; lu.push_back((unsigned short)a[e]); lv.push_back((unsigned short)b[e]); }
            }
            le.push_back((int)lu.size());
            i = j;
        }
    }
    const int K = (int)lw.size();
    {
        int MM = (int)lu.size();
        wpad.resize(MM + 2); ppad.resize(MM + 2);
        wpad[0] = INT_MIN; wpad[MM + 1] = INT_MAX;
        ppad[0] = 0; ppad[MM + 1] = 0;
        int t = 1;
        for (int L = 0; L < K; L++)
            for (int q = lb[L]; q < le[L]; q++, t++) {
                wpad[t] = (int)lw[L];
                ppad[t] = (unsigned)lu[q] | ((unsigned)lv[q] << 10);
            }
    }

    // ---- 询问：升序 + 去重（题面保证严格递增；这里防御性处理） ----
    vector<ll> xs;
    vector<int> uid(Q);      // 每个询问在去重升序表中的下标
    if (sortedIn) {
        for (int i = 0; i < Q; i++) {
            if (i == 0 || raw[i] != raw[i - 1]) xs.push_back(raw[i]);
            uid[i] = (int)xs.size() - 1;
        }
    } else {
        vector<int> qi(Q);
        for (int i = 0; i < Q; i++) qi[i] = i;
        sort(qi.begin(), qi.end(), [&](int x, int y) { return raw[x] < raw[y]; });
        xs.reserve(Q);
        for (int i = 0; i < Q; i++) {
            if (i == 0 || raw[qi[i]] != raw[qi[i - 1]]) xs.push_back(raw[qi[i]]);
            uid[qi[i]] = (int)xs.size() - 1;
        }
    }
    qx.swap(xs);
    const int U = (int)qx.size();
    ans.assign(U, 0);

    // ---- 按「权值间隙」分组：锚点取权值端点（相邻间隙共享，省一半锚点求值） ----
    {
        vector<ll> fw(K, -1);          // fw[k] = answer(lw[k])，懒计算
        ll f1 = -1, f1e9 = -1;         // 边界锚点
        auto evalAt = [&](ll v) -> ll {
            int ps = (int)(upper_bound(wpad.begin() + 1, wpad.begin() + (int)lu.size() + 1, (int)v) - wpad.begin());
            return evalX(v, ps);
        };
        int i = 0, lvl = 0;
        while (i < U) {
            while (lvl < K && lw[lvl] <= qx[i]) lvl++;
            ll nxt = (lvl < K) ? lw[lvl] : (ll)4e18;
            int j = i;
            while (j < U && qx[j] < nxt) j++;
            // 锚点
            ll aVal, fa, bVal, fb;
            if (lvl == 0) { aVal = 1; if (f1 < 0) f1 = evalAt(1); fa = f1; }
            else { aVal = lw[lvl - 1]; if (fw[lvl - 1] < 0) fw[lvl - 1] = evalAt(aVal); fa = fw[lvl - 1]; }
            if (lvl < K) { bVal = lw[lvl]; if (fw[lvl] < 0) fw[lvl] = evalAt(bVal); fb = fw[lvl]; }
            else { bVal = 1000000000LL; if (f1e9 < 0) f1e9 = evalAt(bVal); fb = f1e9; }
            gPos = (int)(upper_bound(wpad.begin() + 1, wpad.begin() + (int)lu.size() + 1, (int)qx[i]) - wpad.begin());
            // 等于左锚点的询问直接取 fa
            int s0 = i;
            while (s0 < j && qx[s0] == aVal) { ans[s0] = fa; s0++; }
            recA(s0, j - 1, aVal, fa, bVal, fb);
            i = j;
        }
    }

    // ---- 输出（手写整数转字符串，1e6 行） ----
    {
        string buf;
        buf.resize((size_t)Q * 14 + 16);
        size_t p = 0;
        char tmp[24];
        for (int k = 0; k < Q; k++) {
            ll v = ans[uid[k]];
            if (v == 0) { buf[p++] = '0'; buf[p++] = '\n'; continue; }
            int t = 0;
            while (v > 0) { tmp[t++] = (char)('0' + (int)(v % 10)); v /= 10; }
            while (t > 0) buf[p++] = tmp[--t];
            buf[p++] = '\n';
        }
        fwrite(buf.data(), 1, p, stdout);
    }
    return 0;
}
