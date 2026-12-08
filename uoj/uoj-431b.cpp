// UOJ #431 【集训队作业2018】time map
// 广义线段树 + 区间 AND/OR/XOR 修改 + 按 popcount 奇偶下降询问
// 做法：
//  * 节点值 = 其区间的 AND；维护"位置线段树"支持区间与/或/异或 与 区间 AND 查询
//    （(AND,OR) 在逐位变换 f(a)=(a&A)^B 下封闭，懒标记 2 个 mask）
//  * 询问沿树下降：区间不断收缩，故 AND 值按位单调增益，最多 30 次变化 ⇒ 路径分成 <=31 段
//    每段内方向恒定、值恒为 y；用"区间内最右/最左的坏位" + 链上二分一次跳完整段
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <algorithm>
using namespace std;

static const int ALL = (1 << 30) - 1;

// ---------- fast input ----------
static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) return -1; }
    return ibuf[ipos++];
}
static inline int readInt() {
    int c = gc(); while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return -1;
    int x = 0; while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
// ---------- output ----------
static char obuf[1 << 22]; static int opos = 0;
static inline void outFlush() { if (opos) { fwrite(obuf, 1, opos, stdout); opos = 0; } }
static inline void outChar(char c) { if (opos + 1 >= (int)sizeof(obuf)) outFlush(); obuf[opos++] = c; }
static void outLL(long long x) {
    char t[24]; int k = 0;
    if (x == 0) { outChar('0'); return; }
    while (x > 0) { t[k++] = char('0' + x % 10); x /= 10; }
    while (k) outChar(t[--k]);
}

int n, q;

// ---------- position segment tree: (AND,OR) + lazy f(a)=(a&A)^B ----------
static vector<int> tA, tO, lzA, lzB;
static inline void applyTag(int node, int A, int B) {
    int a = tA[node], o = tO[node];
    // 位属于 A&B: 取反 ; 属于 A&~B: 保持 ; 属于 ~A: 常数 B
    int inv = A & B, keep = A & ~B, con = B & ~A;
    int na = (a & keep) | ((~o) & inv) | con;
    int no = (o & keep) | ((~a) & inv) | con;
    tA[node] = na & ALL; tO[node] = no & ALL;
    lzA[node] = lzA[node] & A;
    lzB[node] = (lzB[node] & A) ^ B;
}
static inline void push(int node) {
    int A = lzA[node], B = lzB[node];
    if (A != ALL || B != 0) {
        applyTag(node << 1, A, B);
        applyTag(node << 1 | 1, A, B);
        lzA[node] = ALL; lzB[node] = 0;
    }
}
static void build(int node, int l, int r, const vector<int>& a) {
    lzA[node] = ALL; lzB[node] = 0;
    if (l == r) { tA[node] = tO[node] = a[l]; return; }
    int mid = (l + r) >> 1;
    build(node << 1, l, mid, a);
    build(node << 1 | 1, mid + 1, r, a);
    tA[node] = tA[node << 1] & tA[node << 1 | 1];
    tO[node] = tO[node << 1] | tO[node << 1 | 1];
}
static void update(int node, int l, int r, int ql, int qr, int A, int B) {
    if (ql <= l && r <= qr) { applyTag(node, A, B); return; }
    push(node);
    int mid = (l + r) >> 1;
    if (ql <= mid) update(node << 1, l, mid, ql, qr, A, B);
    if (qr > mid) update(node << 1 | 1, mid + 1, r, ql, qr, A, B);
    tA[node] = tA[node << 1] & tA[node << 1 | 1];
    tO[node] = tO[node << 1] | tO[node << 1 | 1];
}
static int queryAND(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return tA[node];
    push(node);
    int mid = (l + r) >> 1, res = ALL;
    if (ql <= mid) res &= queryAND(node << 1, l, mid, ql, qr);
    if (qr > mid) res &= queryAND(node << 1 | 1, mid + 1, r, ql, qr);
    return res;
}
// 左跳阈值 z = 最小的 p∈[l,r] 使 (AND(l..p) & M)==0  （M = ~y，y 为当前节点值）
// 沿区间从左到右吸收 canonical 块；整块吸收后 acc 仍含 M 位则继续，否则在块内下降到具体位置
static int firstKill(int node, int l, int r, int ql, int qr, int M, int& acc) {
    if (qr < l || r < ql) return 0;
    if (ql <= l && r <= qr) {
        int na = acc & tA[node];
        if (na & M) { acc = na; return 0; }
        while (l != r) {
            push(node);
            int mid = (l + r) >> 1;
            int cand = acc & tA[node << 1];
            if (cand & M) { acc = cand; node = node << 1 | 1; l = mid + 1; }
            else { node = node << 1; r = mid; }
        }
        return l;
    }
    push(node);
    int mid = (l + r) >> 1;
    int res = firstKill(node << 1, l, mid, ql, qr, M, acc);
    if (!res) res = firstKill(node << 1 | 1, mid + 1, r, ql, qr, M, acc);
    return res;
}
// 右跳阈值 Z = 最大的 p∈[l,r] 使 (AND(p..r) & M)==0 ；同样的搜索但从右往左吸收
static int lastKill(int node, int l, int r, int ql, int qr, int M, int& acc) {
    if (qr < l || r < ql) return 0;
    if (ql <= l && r <= qr) {
        int na = acc & tA[node];
        if (na & M) { acc = na; return 0; }
        while (l != r) {
            push(node);
            int mid = (l + r) >> 1;
            int cand = acc & tA[node << 1 | 1];
            if (cand & M) { acc = cand; node = node << 1; r = mid; }
            else { node = node << 1 | 1; l = mid + 1; }
        }
        return l;
    }
    push(node);
    int mid = (l + r) >> 1;
    int res = lastKill(node << 1 | 1, mid + 1, r, ql, qr, M, acc);
    if (!res) res = lastKill(node << 1, l, mid, ql, qr, M, acc);
    return res;
}

// ---------- generalized segment tree structure ----------
static vector<int> nl, nr, lc, rc, par;
static vector<int> idxL, endL, idxR, endR;
static vector<int> chainLR, chainLN, chainRL, chainRN;

// ---------- hash: (l,r) -> node ----------
static vector<uint64_t> hkey; static vector<int> hval; static uint32_t hmask;
static inline uint64_t mix64(uint64_t x) {
    x ^= x >> 33; x *= 0xff51afd7ed558ccdULL; x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL; x ^= x >> 33; return x;
}
static inline void hput(uint64_t key, int id) {
    uint32_t p = (uint32_t)(mix64(key) & hmask);
    while (hkey[p] != 0) p = (p + 1) & hmask;
    hkey[p] = key; hval[p] = id;
}
static inline int hget(uint64_t key) {
    uint32_t p = (uint32_t)(mix64(key) & hmask);
    while (hkey[p] != 0) { if (hkey[p] == key) return hval[p]; p = (p + 1) & hmask; }
    return 0;
}

int main() {
    n = readInt(); q = readInt();
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) a[i] = readInt();

    int tot = 2 * n - 1;
    tA.assign(4 * n + 4, ALL); tO.assign(4 * n + 4, 0);
    lzA.assign(4 * n + 4, ALL); lzB.assign(4 * n + 4, 0);
    build(1, 1, n, a);

    nl.assign(tot + 1, 0); nr.assign(tot + 1, 0);
    lc.assign(tot + 1, 0); rc.assign(tot + 1, 0); par.assign(tot + 1, 0);
    {
        vector<int> stL, stR, stP, stD; // 栈：区间 + 父 + 左右
        stL.reserve(n); stR.reserve(n); stP.reserve(n); stD.reserve(n);
        stL.push_back(1); stR.push_back(n); stP.push_back(0); stD.push_back(0);
        int cnt = 0;
        while (!stL.empty()) {
            int l = stL.back(), r = stR.back(), p = stP.back(), d = stD.back();
            stL.pop_back(); stR.pop_back(); stP.pop_back(); stD.pop_back();
            int u = ++cnt;
            nl[u] = l; nr[u] = r; par[u] = p;
            if (p) { if (d == 1) lc[p] = u; else rc[p] = u; }
            if (l < r) {
                int m = readInt();
                stL.push_back(m + 1); stR.push_back(r); stP.push_back(u); stD.push_back(0);
                stL.push_back(l); stR.push_back(m); stP.push_back(u); stD.push_back(1);
            }
        }
    }

    // hash build
    {
        uint32_t hs = 1;
        while ((uint64_t)hs < (uint64_t)tot * 2) hs <<= 1;
        hkey.assign(hs, 0); hval.assign(hs, 0); hmask = hs - 1;
        for (int u = 1; u <= tot; u++) hput((uint64_t)nl[u] * (n + 1) + nr[u], u);
    }

    // 左链：head = 根 或 右儿子；沿左儿子下行。rightChainL 用 nr，严格递减
    idxL.assign(tot + 1, 0); endL.assign(tot + 1, 0);
    idxR.assign(tot + 1, 0); endR.assign(tot + 1, 0);
    chainLR.assign(tot + 1, 0); chainLN.assign(tot + 1, 0);
    chainRL.assign(tot + 1, 0); chainRN.assign(tot + 1, 0);
    {
        int gc = 0;
        for (int u = 1; u <= tot; u++) {
            bool head = (par[u] == 0) || (lc[par[u]] != u);
            if (!head) continue;
            int base = gc;
            for (int v = u; v; v = lc[v]) { idxL[v] = gc; chainLR[gc] = nr[v]; chainLN[gc] = v; gc++; }
            for (int v = u; v; v = lc[v]) endL[v] = gc;
            (void)base;
        }
        gc = 0;
        for (int u = 1; u <= tot; u++) {
            bool head = (par[u] == 0) || (rc[par[u]] != u);
            if (!head) continue;
            for (int v = u; v; v = rc[v]) { idxR[v] = gc; chainRL[gc] = nl[v]; chainRN[gc] = v; gc++; }
            for (int v = u; v; v = rc[v]) endR[v] = gc;
        }
    }

    for (int qi = 0; qi < q; qi++) {
        int t = readInt();
        if (t == 4) {
            int l = readInt(), r = readInt();
            int u = hget((uint64_t)l * (n + 1) + r);
            long long total = 0;
            for (;;) {
                int y = queryAND(1, 1, n, nl[u], nr[u]);
                int M = ALL & ~y;
                if (lc[u] == 0) { total += y; break; }
                if (M == 0) { // 全 1，永远向右，直达叶子
                    long long cnt = endR[u] - idxR[u];
                    total += (long long)y * cnt;
                    break;
                }
                if (__builtin_popcount((unsigned)y) & 1) {
                    // 向左：z = 前缀 AND 首次清零处；本段 = 左链上 nr >= z 的节点
                    int acc = ALL;
                    int z = firstKill(1, 1, n, nl[u], nr[u], M, acc);
                    int lo = idxL[u], hi = endL[u] - 1, ans = endL[u];
                    while (lo <= hi) {
                        int mid = (lo + hi) >> 1;
                        if (chainLR[mid] < z) { ans = mid; hi = mid - 1; } else lo = mid + 1;
                    }
                    long long cnt = ans - idxL[u];
                    total += (long long)y * cnt;
                    if (ans == endL[u]) break;
                    u = chainLN[ans];
                } else {
                    // 向右：Z = 后缀 AND 首次清零处；本段 = 右链上 nl <= Z 的节点
                    int acc = ALL;
                    int z = lastKill(1, 1, n, nl[u], nr[u], M, acc);
                    int lo = idxR[u], hi = endR[u] - 1, ans = endR[u];
                    while (lo <= hi) {
                        int mid = (lo + hi) >> 1;
                        if (chainRL[mid] > z) { ans = mid; hi = mid - 1; } else lo = mid + 1;
                    }
                    long long cnt = ans - idxR[u];
                    total += (long long)y * cnt;
                    if (ans == endR[u]) break;
                    u = chainRN[ans];
                }
            }
            outLL(total); outChar('\n');
        } else {
            int l = readInt(), r = readInt(), x = readInt();
            int A, B;
            if (t == 1) { A = x; B = 0; }
            else if (t == 2) { A = ALL ^ x; B = x; }
            else { A = ALL; B = x; }
            update(1, 1, n, l, r, A, B);
        }
    }
    outFlush();
    return 0;
}
