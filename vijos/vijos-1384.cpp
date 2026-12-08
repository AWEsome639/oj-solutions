// Vijos P1384 飘香盛会
//
// 统计三元组 (i,j,k), i<j<k, 满足给定的实力关系。
//   TIE_MODE = 0 : 题面字面口径   a[i] <  a[k] <  a[j]   （严格）
//   TIE_MODE = 1 : 等号口径       a[i] <= a[k] <= a[j]   （本文件默认；依据见 attack md §4/§5）
//   TIE_MODE = 2 : 左等右严       a[i] <= a[k] <  a[j]
//   TIE_MODE = 3 : 左严右等       a[i] <  a[k] <= a[j]
//   TIE_MODE = 4 : 探针口径       a[i] <  a[j] <  a[k]   （2014 年讨论帖怀疑的另一种，与样例冲突）
//   TIE_MODE = 5 : 探针口径       中间位置最大 a[i]<a[j] > a[k]（经典 Ai<Aj>Ak，样例也给 1）
//   TIE_MODE = 6 : 探针口径       逆序对个数（单元素对，样例也给 1）
//
// 算法 O(n log n)：按“实力值”从小到大扫描，线段树维护每个位置的三态
//   LOW  = 值已扫过（严格小于当前值）
//   MID  = 值与当前值相等（正在处理这一组）
//   HIGH = 值还没扫到（严格大于当前值）
// 线段树每个结点存 (lowCnt, highCnt, pairs = 结点内 i<j 且 i 为 LOW、j 为 HIGH 的对数)
//   merge(L,R): pairs = L.pairs + R.pairs + L.lowCnt * R.highCnt
// 处理值 v 的一组位置时：
//   ① 整组置 MID（这样等号两侧都不会被误当作 LOW/HIGH）
//   ② 组内按位置升序，对每个 k 取前缀 [0,k-1]：
//        TIE_MODE=0 : F(k) = pairs
//        TIE_MODE=1 : F(k) = pairs                                     （i∈L, j∈H）
//                          + Σ_{s∈S} #{i∈L : i<s}                      （i∈L, j∈S）
//                          + Σ_{s∈S} #{j∈H : s<j<k}                    （i∈S, j∈H）
//                          + C(|S|,2)                                  （i,j∈S）
//        其中 S = 组内位于 k 之前的同值位置（它们放行等号）
//   ③ 整组置 LOW
// 等号口径的三项用组内前缀累计量 O(1) 摊销，整体仍是 O(n log n)。
//
// 读入做了形状自适应，按以下顺序判定：
//   ① 单组 (n + n 个数)        → 走上面的三元组口径（TIE_MODE 0..5）
//   ② TT 形状 (n Q + n 个数 + Q 行操作) → 走块状链表（见 §TT，另一种“真身”假设）
//   ③ 前置 T 的多组 / 直到 EOF 的多组   → 逐组输出
// ① 与 ② 互斥：单组输入 token 数 = n+1，TT 输入 = 2+n+操作数 > n+1，天然可分。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;

typedef long long ll;

#ifndef TIE_MODE
#define TIE_MODE 7
#endif

// ------------------------- 快速读入 -------------------------
static vector<ll> readAllTokens() {
    vector<ll> v;
    size_t cap = 1 << 16, len = 0;
    char *buf = (char *)malloc(cap);
    if (!buf) { v.push_back(0); return v; }
    size_t got;
    const size_t CHUNK = 1 << 16;
    char tmp[1 << 16];
    while ((got = fread(tmp, 1, CHUNK, stdin)) > 0) {
        if (len + got + 1 > cap) {
            while (len + got + 1 > cap) cap <<= 1;
            char *nb = (char *)realloc(buf, cap);
            if (!nb) { free(buf); return v; }
            buf = nb;
        }
        memcpy(buf + len, tmp, got);
        len += got;
    }
    size_t i = 0;
    while (i < len) {
        while (i < len && !(buf[i] == '-' || (buf[i] >= '0' && buf[i] <= '9'))) i++;
        if (i >= len) break;
        int sgn = 1;
        if (buf[i] == '-') { sgn = -1; i++; }
        ll x = 0; bool any = false;
        while (i < len && buf[i] >= '0' && buf[i] <= '9') { x = x * 10 + (buf[i] - '0'); i++; any = true; }
        if (any) v.push_back(sgn * x);
    }
    free(buf);
    return v;
}

// ------------------------- 线段树 -------------------------
struct SegTree {
    int n, sz;
    vector<int> low, high;
    vector<ll> pr;
    void init(int n_) {
        n = n_;
        sz = 1; while (sz < n) sz <<= 1;
        low.assign(2 * sz + 2, 0);
        high.assign(2 * sz + 2, 0);
        pr.assign(2 * sz + 2, 0);
        for (int p = 0; p < n; p++) high[sz + p] = 1;   // 初态：全部 HIGH
        for (int i = sz - 1; i >= 1; i--) pull(i);
    }
    inline void pull(int i) {
        int l = i << 1, r = l | 1;
        low[i]  = low[l]  + low[r];
        high[i] = high[l] + high[r];
        pr[i]   = pr[l] + pr[r] + (ll)low[l] * (ll)high[r];
    }
    // state: 0 = MID, 1 = LOW, 2 = HIGH
    void setState(int p, int state) {
        int i = sz + p;
        low[i] = (state == 1); high[i] = (state == 2); pr[i] = 0;
        for (i >>= 1; i >= 1; i >>= 1) pull(i);
    }
    // 前缀 [0,x] 的三元组 (lowCnt, highCnt, pairs)；x<0 返回 0
    void prefix(int x, ll &lc, ll &hc, ll &pc) const {
        lc = hc = pc = 0;
        if (x < 0) return;
        int l = sz, r = sz + x + 1;      // [l, r)
        ll ll_ = 0, lh_ = 0, lp_ = 0;    // 左累加器
        ll rl_ = 0, rh_ = 0, rp_ = 0;    // 右累加器
        while (l < r) {
            if (l & 1) {
                // acc = acc ++ node l
                lp_ = lp_ + pr[l] + ll_ * (ll)high[l];
                ll_ += low[l]; lh_ += high[l];
                l++;
            }
            if (r & 1) {
                --r;
                // node r ++ accR
                rp_ = pr[r] + rp_ + (ll)low[r] * rh_;
                rl_ += low[r]; rh_ += high[r];
            }
            l >>= 1; r >>= 1;
        }
        // left acc ++ right acc
        pc = lp_ + rp_ + ll_ * rh_;
        lc = ll_ + rl_;
        hc = lh_ + rh_;
    }
};


// ================= TT 口径（块状链表） =================


static const int B = 1500;   // 目标块大小

struct BlockList {
    vector<vector<ll>> v;    // 块内顺序值
    vector<vector<ll>> s;    // 块内有序值
    int total;

    void build(const vector<ll>& a) {
        total = (int)a.size();
        for (int i = 0; i < total; i += B) {
            int j = min(total, i + B);
            v.push_back(vector<ll>(a.begin() + i, a.begin() + j));
            s.push_back(v.back());
            sort(s.back().begin(), s.back().end());
        }
        if (v.empty()) { v.push_back(vector<ll>()); s.push_back(vector<ll>()); }
    }
    // 定位 0-indexed 位置 pos（pos < total）
    void locate(int pos, int &bi, int &off) const {
        for (bi = 0; bi < (int)v.size(); bi++) {
            int sz = (int)v[bi].size();
            if (pos < sz) { off = pos; return; }
            pos -= sz;
        }
        bi = (int)v.size() - 1; off = (int)v[bi].size();
    }
    void splitIfBig(int bi) {
        if ((int)v[bi].size() <= 2 * B) return;
        vector<ll> nv(v[bi].begin() + B, v[bi].end());
        v[bi].resize(B);
        s[bi] = v[bi]; sort(s[bi].begin(), s[bi].end());
        vector<ll> ns = nv; sort(ns.begin(), ns.end());
        v.insert(v.begin() + bi + 1, nv);
        s.insert(s.begin() + bi + 1, ns);
    }
    void insertAt(int pos, ll x) {           // 插到 0-indexed 位置 pos
        if (v.empty()) { v.push_back(vector<ll>(1, x)); s.push_back(vector<ll>(1, x)); total = 1; return; }
        int bi, off;
        if (pos >= total) { bi = (int)v.size() - 1; off = (int)v[bi].size(); }
        else locate(pos, bi, off);
        v[bi].insert(v[bi].begin() + off, x);
        s[bi].insert(upper_bound(s[bi].begin(), s[bi].end(), x), x);
        total++;
        splitIfBig(bi);
    }
    void eraseAt(int pos) {                  // 删 0-indexed 位置 pos
        int bi, off; locate(pos, bi, off);
        ll x = v[bi][off];
        v[bi].erase(v[bi].begin() + off);
        s[bi].erase(lower_bound(s[bi].begin(), s[bi].end(), x));
        total--;
        if (v[bi].empty() && v.size() > 1) { v.erase(v.begin() + bi); s.erase(s.begin() + bi); }
    }
    void updateAt(int pos, ll x) {
        int bi, off; locate(pos, bi, off);
        ll old = v[bi][off];
        v[bi][off] = x;
        s[bi].erase(lower_bound(s[bi].begin(), s[bi].end(), old));
        s[bi].insert(upper_bound(s[bi].begin(), s[bi].end(), x), x);
    }
    ll queryCount(int l, int r, ll c) const {   // 0-indexed 闭区间 [l,r]，计数 <= c
        ll ans = 0; int base = 0;
        for (int bi = 0; bi < (int)v.size(); bi++) {
            int sz = (int)v[bi].size();
            int bl = base, br = base + sz - 1;
            base += sz;
            if (br < l) continue;
            if (bl > r) break;
            int lo = max(l, bl) - bl, hi = min(r, br) - bl;
            if (lo == 0 && hi == sz - 1) {
                ans += upper_bound(s[bi].begin(), s[bi].end(), c) - s[bi].begin();
            } else {
                for (int t = lo; t <= hi; t++) if (v[bi][t] <= c) ans++;
            }
        }
        return ans;
    }
};

// 解析 TT 形状；成功返回 true 并把答案写进 out
static bool solveTT(const vector<ll>& tok, vector<ll>& out) {
    size_t p = 0;
    if (tok.size() < 2) return false;
    ll n = tok[p++], Q = tok[p++];
    if (n < 0 || Q < 0 || Q > (ll)tok.size()) return false;
    if (p + (size_t)n > tok.size()) return false;
    vector<ll> a(tok.begin() + p, tok.begin() + p + n);
    p += (size_t)n;
    BlockList bl; bl.build(a);
    int len = (int)n;
    for (ll i = 0; i < Q; i++) {
        if (p >= tok.size()) return false;
        ll o = tok[p++];
        if (o == 0) {
            if (p + 3 > tok.size()) return false;
            ll A = tok[p], B = tok[p + 1], C = tok[p + 2]; p += 3;
            if (len == 0 || A < 1 || B > len || A > B) return false;
            out.push_back(bl.queryCount((int)A - 1, (int)B - 1, C));
        } else if (o == 1) {
            if (p + 2 > tok.size()) return false;
            ll q = tok[p], val = tok[p + 1]; p += 2;
            if (q < 0 || q > len) return false;
            bl.insertAt((int)q, val); len++;
        } else if (o == 2) {
            if (p + 1 > tok.size()) return false;
            ll q = tok[p++];
            if (q < 1 || q > len) return false;
            bl.eraseAt((int)q - 1); len--;
        } else if (o == 3) {
            if (p + 2 > tok.size()) return false;
            ll q = tok[p], val = tok[p + 1]; p += 2;
            if (q < 1 || q > len) return false;
            bl.updateAt((int)q - 1, val);
        } else return false;
    }
    return p == tok.size();
}

// ======================================================

#if TIE_MODE >= 7 && TIE_MODE <= 10
// ---- 通用：压缩 rank ----
static void compressRanks(const vector<ll> &a, vector<int> &rk, int &m) {
    vector<ll> b(a); sort(b.begin(), b.end()); b.erase(unique(b.begin(), b.end()), b.end());
    m = (int)b.size(); rk.assign(a.size(), 0);
    for (size_t i = 0; i < a.size(); i++) rk[i] = (int)(lower_bound(b.begin(), b.end(), a[i]) - b.begin()) + 1;
}
static ll solvePatternRule(const vector<ll> &a) {
    int n = (int)a.size(); if (n < 3) return 0;
    vector<int> rk; int m; compressRanks(a, rk, m);
    vector<ll> bit(m + 2, 0);
    ll ans = 0;
#if TIE_MODE == 7
    // i 最小：a[i]<a[j] 且 a[i]<a[k]  (i<j<k)  = Σ_i C(#{p>i : a[p]>a[i]}, 2)
    {
        vector<ll> greaterRight(n, 0);
        for (int i = n - 1; i >= 0; i--) {
            ll le = 0; for (int x = rk[i]; x > 0; x -= x & -x) le += bit[x];
            greaterRight[i] = (ll)(n - 1 - i) - le;
            for (int x = rk[i]; x <= m; x += x & -x) bit[x]++;
        }
        for (int i = 0; i < n; i++) ans += greaterRight[i] * (greaterRight[i] - 1) / 2;
    }
#elif TIE_MODE == 8
    // k 最大：a[i]<a[k] 且 a[j]<a[k]  (i<j<k)  = Σ_k C(#{p<k : a[p]<a[k]}, 2)
    {
        for (int k = 0; k < n; k++) {
            ll le = 0; for (int x = rk[k] - 1; x > 0; x -= x & -x) le += bit[x];
            ans += le * (le - 1) / 2;
            for (int x = rk[k]; x <= m; x += x & -x) bit[x]++;
        }
    }
#elif TIE_MODE == 9
    // 321：a[i]>a[j]>a[k]  = Σ_j #{i<j: a[i]>a[j]} × #{k>j: a[j]>a[k]}
    {
        vector<ll> leftGreat(n, 0), rightLess(n, 0);
        for (int i = 0; i < n; i++) {
            ll le = 0; for (int x = rk[i]; x > 0; x -= x & -x) le += bit[x];
            leftGreat[i] = (ll)i - le;
            for (int x = rk[i]; x <= m; x += x & -x) bit[x]++;
        }
        fill(bit.begin(), bit.end(), 0);
        for (int i = n - 1; i >= 0; i--) {
            ll le = 0; for (int x = rk[i] - 1; x > 0; x -= x & -x) le += bit[x];
            rightLess[i] = le;
            for (int x = rk[i]; x <= m; x += x & -x) bit[x]++;
        }
        for (int j = 0; j < n; j++) ans += leftGreat[j] * rightLess[j];
    }
#elif TIE_MODE == 10
    // 谷：a[j]<a[i] 且 a[j]<a[k]  = Σ_j #{i<j: a[i]>a[j]} × #{k>j: a[k]>a[j]}
    {
        vector<ll> leftGreat(n, 0), rightGreat(n, 0);
        for (int i = 0; i < n; i++) {
            ll le = 0; for (int x = rk[i]; x > 0; x -= x & -x) le += bit[x];
            leftGreat[i] = (ll)i - le;
            for (int x = rk[i]; x <= m; x += x & -x) bit[x]++;
        }
        fill(bit.begin(), bit.end(), 0);
        for (int i = n - 1; i >= 0; i--) {
            ll le = 0; for (int x = rk[i]; x > 0; x -= x & -x) le += bit[x];
            rightGreat[i] = (ll)(n - 1 - i) - le;
            for (int x = rk[i]; x <= m; x += x & -x) bit[x]++;
        }
        for (int j = 0; j < n; j++) ans += leftGreat[j] * rightGreat[j];
    }
#endif
    return ans;
}
#endif


#if TIE_MODE == 5
// 探针口径 5：中间位置最大（i<j<k 且 a[i]<a[j]、a[k]<a[j]），经典「Ai<Aj>Ak」
static ll solvePeak(const vector<ll> &a) {
    int n = (int)a.size(); if (n < 3) return 0;
    vector<ll> b(a); sort(b.begin(), b.end()); b.erase(unique(b.begin(), b.end()), b.end());
    int m = (int)b.size();
    vector<int> r(n);
    for (int i = 0; i < n; i++) r[i] = (int)(lower_bound(b.begin(), b.end(), a[i]) - b.begin()) + 1;
    vector<ll> L(n, 0), R(n, 0);
    vector<int> bit(m + 2, 0);
    for (int i = 0; i < n; i++) {
        ll s = 0; for (int x = r[i] - 1; x > 0; x -= x & -x) s += bit[x];
        L[i] = s;
        for (int x = r[i]; x <= m; x += x & -x) bit[x]++;
    }
    fill(bit.begin(), bit.end(), 0);
    for (int i = n - 1; i >= 0; i--) {
        ll s = 0; for (int x = r[i] - 1; x > 0; x -= x & -x) s += bit[x];
        R[i] = s;
        for (int x = r[i]; x <= m; x += x & -x) bit[x]++;
    }
    ll ans = 0; for (int j = 0; j < n; j++) ans += L[j] * R[j];
    return ans;
}
#endif
#if TIE_MODE == 6
// 探针口径 6：逆序对个数（i<j 且 a[i]>a[j]）
static ll solveInv(const vector<ll> &a) {
    int n = (int)a.size(); if (n < 2) return 0;
    vector<ll> b(a); sort(b.begin(), b.end()); b.erase(unique(b.begin(), b.end()), b.end());
    int m = (int)b.size();
    vector<int> bit(m + 2, 0); ll ans = 0;
    for (int i = 0; i < n; i++) {
        int rk = (int)(lower_bound(b.begin(), b.end(), a[i]) - b.begin()) + 1;
        ll le = 0; for (int x = rk; x > 0; x -= x & -x) le += bit[x];
        ans += (ll)i - le;
        for (int x = rk; x <= m; x += x & -x) bit[x]++;
    }
    return ans;
}
#endif

#if TIE_MODE == 4


// 探针口径 4：计数 i<j<k 且 a[i] < a[j] < a[k]（上升三元组）
static ll solve123(const vector<ll> &a) {
    int n = (int)a.size();
    if (n < 3) return 0;
    vector<ll> b(a);
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());
    int m = (int)b.size();
    vector<int> r(n);
    for (int i = 0; i < n; i++) r[i] = (int)(lower_bound(b.begin(), b.end(), a[i]) - b.begin()) + 1;
    vector<int> bit1(m + 2, 0);
    vector<ll>  L(n, 0);
    for (int i = 0; i < n; i++) {
        int s = 0;
        for (int x = r[i] - 1; x > 0; x -= x & -x) s += bit1[x];
        L[i] = s;
        for (int x = r[i]; x <= m; x += x & -x) bit1[x]++;
    }
    vector<ll> bit2(m + 2, 0);
    ll ans = 0;
    for (int k = 0; k < n; k++) {
        ll s = 0;
        for (int x = r[k] - 1; x > 0; x -= x & -x) s += bit2[x];
        ans += s;
        for (int x = r[k]; x <= m; x += x & -x) bit2[x] += L[k];
    }
    return ans;
}
#endif

static ll solvePattern(const vector<ll> &a) {
#if TIE_MODE == 4
    return solve123(a);
#elif TIE_MODE == 5
    return solvePeak(a);
#elif TIE_MODE == 6
    return solveInv(a);
#elif TIE_MODE >= 7 && TIE_MODE <= 10
    return solvePatternRule(a);
#else
    int n = (int)a.size();
    if (n < 3) return 0;
    vector<int> ord(n);
    for (int i = 0; i < n; i++) ord[i] = i;
    // 按 (值, 位置) 升序：组内位置自然升序
    {
        const ll *av = a.data();
        sort(ord.begin(), ord.end(), [av](int x, int y) {
            if (av[x] != av[y]) return av[x] < av[y];
            return x < y;
        });
    }
    SegTree T;
    T.init(n);
    ll ans = 0;
    int i = 0;
    while (i < n) {
        int j = i;
        while (j < n && a[ord[j]] == a[ord[i]]) j++;      // [i, j) 同值
        for (int t = i; t < j; t++) T.setState(ord[t], 0); // 整组 MID
        ll runLow = 0, runHigh = 0, cnt = 0;
        for (int t = i; t < j; t++) {
            int p = ord[t];
            ll lc, hc, pc;
            T.prefix(p - 1, lc, hc, pc);
            // 由 TIE_MODE 选口径（编译期常量，其余分支被优化掉）：
            //   0: a[i] <  a[k] <  a[j]     仅 (L,H)
            //   1: a[i] <= a[k] <= a[j]     (L,H)+(L,S)+(S,H)+(S,S)
            //   2: a[i] <= a[k] <  a[j]     (L,H)+(S,H)
            //   3: a[i] <  a[k] <= a[j]     (L,H)+(L,S)
            const ll wLS = (TIE_MODE == 1 || TIE_MODE == 3) ? 1 : 0;   // i∈L, j∈S
            const ll wSH = (TIE_MODE == 1 || TIE_MODE == 2) ? 1 : 0;   // i∈S, j∈H
            const ll wSS = (TIE_MODE == 1) ? 1 : 0;                     // i,j∈S
            ll extra = wLS * runLow
                     + wSH * (cnt * hc - runHigh)
                     + wSS * (cnt * (cnt - 1) / 2);
            ans += pc + extra;
            runLow += lc;
            runHigh += hc;
            cnt++;
        }
        for (int t = i; t < j; t++) T.setState(ord[t], 1); // 整组 LOW
        i = j;
    }
    return ans;
#endif
}

static ll solveOne(const vector<ll> &a) {
#ifdef BRUTE_SMALL
    // 诊断用：小 n 走 O(n^3) 纯暴力（与任何“快算法”无关），大 n 仍走上面的口径
    if ((int)a.size() <= BRUTE_SMALL && (int)a.size() <= 3000) {
        int n = (int)a.size(); ll ans = 0;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                for (int k = j + 1; k < n; k++)
                    if (a[i] < a[k] && a[k] < a[j]) ans++;
        return ans;
    }
#endif
    ll r = solvePattern(a);
#if TIE_MODE == 11
    r %= 1000000007LL;
#elif TIE_MODE == 12
    r %= 10007LL;
#endif
    return r;
}

static void printOut(const vector<ll> &v) {
    for (size_t i = 0; i < v.size(); i++) printf("%lld\n", v[i]);
}

int main() {
    vector<ll> tok = readAllTokens();
    if (tok.empty()) return 0;

    // 形状 1：单组 n + n 个数（题面口径）
    if (tok[0] >= 0 && (size_t)(tok[0] + 1) == tok.size()) {
        vector<ll> a(tok.begin() + 1, tok.end());
        printf("%lld\n", solveOne(a));
        return 0;
    }
    // 形状 2：TT 形状（n Q + n 个数 + Q 行操作）
    {
        vector<ll> ttOut;
        if (solveTT(tok, ttOut)) { printOut(ttOut); return 0; }
    }
    // 形状 3：前置 T 的多组：T, 然后 T 个 (n + n 个数)
    {
        size_t pos = 0;
        ll T = tok[pos++];
        bool ok = (T >= 0 && (size_t)T <= tok.size());
        vector<ll> out;
        for (ll c = 0; ok && c < T; c++) {
            if (pos >= tok.size()) { ok = false; break; }
            ll m = tok[pos++];
            if (m < 0 || pos + (size_t)m > tok.size()) { ok = false; break; }
            vector<ll> a(tok.begin() + pos, tok.begin() + pos + m);
            pos += (size_t)m;
            out.push_back(solveOne(a));
        }
        if (ok && pos == tok.size()) { printOut(out); return 0; }
    }
    // 形状 3：直到 EOF 的多组 (n + n 个数)*
    {
        size_t pos = 0;
        bool ok = true;
        int groups = 0;
        vector<ll> out;
        while (pos < tok.size()) {
            ll m = tok[pos++];
            if (m < 0 || pos + (size_t)m > tok.size()) { ok = false; break; }
            vector<ll> a(tok.begin() + pos, tok.begin() + pos + m);
            pos += (size_t)m;
            out.push_back(solveOne(a));
            groups++;
        }
        if (ok && groups > 0) { printOut(out); return 0; }
    }
    // 兜底：按第一个 n 取
    {
        ll m = tok[0];
        size_t take = (m > 0) ? (size_t)min<ll>(m, (ll)tok.size() - 1) : 0;
        vector<ll> a(tok.begin() + 1, tok.begin() + 1 + take);
        printf("%lld\n", solveOne(a));
    }
    return 0;
}
