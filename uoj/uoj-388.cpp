// UOJ #388 【UNR #3】配对树
// 标准 IO（附件仅有 ex_c*.in/.ans，无 xxx.h + grader.cpp），必须有 main。
//
// 结论：树上点集的最小权完美配对费用 = sum_e w_e * [子树内点数奇]，逐边独立。
// 于是答案 = sum_e w_e * (# 偶数长度区间 [l,r] 使该边一侧点数奇)
//          = sum_e w_e * (# 对 (i,j), 0<=i<j<=m, i≡j (mod 2), b_i != b_j)
// 其中 b_i = (a_1..a_i 中属于该侧的点数) mod 2。逐边独立后，用"线段树合并"：
// 每个结点维护序列位置上的 x_j = [a_j ∈ 该子树] 的异或形态，段内摘要为
// (偶数下标且局部前缀奇偶=0/1 的个数, 奇数下标且局部前缀奇偶=0/1 的个数, 段内 x 的异或)
// 合并左右段时，若左段 x 异或为 1 则右段的局部奇偶整体翻转 —— 可合并的幺半群。
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <utility>
#include <algorithm>

namespace {

const int MOD = 998244353;

// ---------------- 快速读入 ----------------
namespace io {
const size_t BUFCAP = 1 << 22;
char buf[BUFCAP];
size_t len = 0, pos = 0;

inline int getChar() {
    if (pos == len) {
        len = std::fread(buf, 1, BUFCAP, stdin);
        pos = 0;
        if (len == 0) return -1;
    }
    return static_cast<int>(static_cast<unsigned char>(buf[pos++]));
}

inline long long readInt() {
    int c = getChar();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = getChar();
    bool neg = false;
    if (c == '-') { neg = true; c = getChar(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getChar(); }
    return neg ? -x : x;
}
} // namespace io

// ---------------- 可合并摘要线段树（下标 1..m） ----------------
namespace seg {
int *lc = nullptr, *rc = nullptr;
int *c00 = nullptr, *c01 = nullptr; // 偶数下标、局部前缀奇偶 = 0 / 1
int *c10 = nullptr, *c11 = nullptr; // 奇数下标、局部前缀奇偶 = 0 / 1
unsigned char *tt = nullptr;        // 段内 x 的异或（= 段右端局部前缀奇偶）
int tot = 0;

void init(int capacity) {
    lc = static_cast<int *>(std::calloc(static_cast<size_t>(capacity) + 2, sizeof(int)));
    rc = static_cast<int *>(std::calloc(static_cast<size_t>(capacity) + 2, sizeof(int)));
    c00 = static_cast<int *>(std::calloc(static_cast<size_t>(capacity) + 2, sizeof(int)));
    c01 = static_cast<int *>(std::calloc(static_cast<size_t>(capacity) + 2, sizeof(int)));
    c10 = static_cast<int *>(std::calloc(static_cast<size_t>(capacity) + 2, sizeof(int)));
    c11 = static_cast<int *>(std::calloc(static_cast<size_t>(capacity) + 2, sizeof(int)));
    tt = static_cast<unsigned char *>(std::calloc(static_cast<size_t>(capacity) + 2, sizeof(unsigned char)));
    if (!lc || !rc || !c00 || !c01 || !c10 || !c11 || !tt) {
        std::fprintf(stderr, "alloc failed\n");
        std::exit(1);
    }
    tot = 0;
}

inline int alloc() {
    ++tot;
    lc[tot] = rc[tot] = 0;
    c00[tot] = c01[tot] = c10[tot] = c11[tot] = 0;
    tt[tot] = 0;
    return tot;
}

// [l,r] 上全零 x 的摘要：全部局部前缀奇偶 = 0
inline void zeroCounts(int l, int r, int &even0, int &odd0) {
    int ev = r / 2 - (l - 1) / 2; // [l,r] 内偶数的个数
    int len = r - l + 1;
    even0 = ev;
    odd0 = len - ev;
}

inline void toggleLeaf(int o, int parity) {
    if (parity == 0) { std::swap(c00[o], c01[o]); }
    else { std::swap(c10[o], c11[o]); }
    tt[o] ^= 1;
}

void pull(int o, int l, int r) {
    int mid = (l + r) >> 1;
    int L = lc[o], R = rc[o];
    int a00, a01, a10, a11, at;
    int b00, b01, b10, b11, bt;
    if (L) { a00 = c00[L]; a01 = c01[L]; a10 = c10[L]; a11 = c11[L]; at = tt[L]; }
    else { zeroCounts(l, mid, a00, a10); a01 = 0; a11 = 0; at = 0; }
    if (R) { b00 = c00[R]; b01 = c01[R]; b10 = c10[R]; b11 = c11[R]; bt = tt[R]; }
    else { zeroCounts(mid + 1, r, b00, b10); b01 = 0; b11 = 0; bt = 0; }
    if (at) { std::swap(b00, b01); std::swap(b10, b11); }
    c00[o] = a00 + b00;
    c01[o] = a01 + b01;
    c10[o] = a10 + b10;
    c11[o] = a11 + b11;
    tt[o] = static_cast<unsigned char>(at ^ bt);
}

// 在位置 p 上把 x_p 异或 1（即切换）
int ins(int o, int l, int r, int p) {
    if (!o) {
        o = alloc();
        if (l == r) {
            if (l & 1) c10[o] = 1; else c00[o] = 1; // x = 0，局部前缀奇偶 = 0
        } else {
            int a00, a10;
            zeroCounts(l, r, a00, a10);
            c00[o] = a00;
            c10[o] = a10;
        }
    }
    if (l == r) { toggleLeaf(o, l & 1); return o; }
    int mid = (l + r) >> 1;
    if (p <= mid) lc[o] = ins(lc[o], l, mid, p);
    else rc[o] = ins(rc[o], mid + 1, r, p);
    pull(o, l, r);
    return o;
}

// 破坏性合并：叶子处 x 取异或；一侧为空直接复用另一侧
int mg(int a, int b, int l, int r) {
    if (!a) return b;
    if (!b) return a;
    if (l == r) {
        if (c01[b] || c11[b]) toggleLeaf(a, l & 1); // b 的 x = 1
        return a;
    }
    int mid = (l + r) >> 1;
    lc[a] = mg(lc[a], lc[b], l, mid);
    rc[a] = mg(rc[a], rc[b], mid + 1, r);
    pull(a, l, r);
    return a;
}
} // namespace seg

int n = 0, m = 0;

} // namespace

int main() {
    long long vn = io::readInt();
    long long vm = io::readInt();
    if (vn <= 0) { std::printf("0\n"); return 0; }
    n = static_cast<int>(vn);
    m = static_cast<int>(vm);
    if (m <= 0) { std::printf("0\n"); return 0; }

    // 邻接表
    std::vector<int> head(static_cast<size_t>(n) + 2, -1);
    size_t ecap = (n >= 2) ? static_cast<size_t>(2) * static_cast<size_t>(n - 1) : static_cast<size_t>(0);
    std::vector<int> eto(ecap), enxt(ecap), ewt(ecap);
    size_t ecnt = 0;
    for (int i = 1; i <= n - 1; ++i) {
        int u = static_cast<int>(io::readInt());
        int v = static_cast<int>(io::readInt());
        int w = static_cast<int>(io::readInt());
        eto[ecnt] = v; ewt[ecnt] = w; enxt[ecnt] = head[u]; head[u] = static_cast<int>(ecnt); ++ecnt;
        eto[ecnt] = u; ewt[ecnt] = w; enxt[ecnt] = head[v]; head[v] = static_cast<int>(ecnt); ++ecnt;
    }

    // 序列 + 按顶点的出现位置（CSR）
    std::vector<int> a(static_cast<size_t>(m) + 1);
    std::vector<int> cnt(static_cast<size_t>(n) + 2, 0);
    for (int i = 1; i <= m; ++i) {
        a[i] = static_cast<int>(io::readInt());
        ++cnt[a[i]];
    }
    std::vector<int> start(static_cast<size_t>(n) + 2, 0);
    for (int v = 1; v <= n; ++v) start[v + 1] = start[v] + cnt[v];
    std::vector<int> occ(start[n + 1], 0);
    std::vector<int> fillpos(start.begin(), start.begin() + n + 2);
    for (int i = 1; i <= m; ++i) occ[fillpos[a[i]]++] = i;

    // 迭代 DFS（避免深链爆栈）
    std::vector<int> par(static_cast<size_t>(n) + 2, 0);
    std::vector<int> parW(static_cast<size_t>(n) + 2, 0);
    std::vector<char> vis(static_cast<size_t>(n) + 2, 0);
    std::vector<int> stk;
    std::vector<int> ord;
    stk.reserve(static_cast<size_t>(n));
    ord.reserve(static_cast<size_t>(n));
    stk.push_back(1);
    vis[1] = 1;
    while (!stk.empty()) {
        int u = stk.back();
        stk.pop_back();
        ord.push_back(u);
        for (int e = head[u]; e != -1; e = enxt[e]) {
            int v = eto[e];
            if (!vis[v]) {
                vis[v] = 1;
                par[v] = u;
                parW[v] = ewt[e];
                stk.push_back(v);
            }
        }
    }

    // 节点数上界：每次插入最多新建 (log2(m)+2) 个结点
    int capEstimate = static_cast<int>(static_cast<long long>(m) * 20 + 10);
    seg::init(capEstimate);

    std::vector<int> rt(static_cast<size_t>(n) + 2, 0);
    long long ans = 0;

    for (int idx = static_cast<int>(ord.size()) - 1; idx >= 0; --idx) {
        int v = ord[idx];
        int cur = rt[v]; // 子树的孩子已经并入
        for (int k = start[v]; k < start[v + 1]; ++k) cur = seg::ins(cur, 1, m, occ[k]);
        rt[v] = cur;
        if (v != 1) {
            // 边 (par[v], v)，一侧 = subtree(v)
            long long c0 = static_cast<long long>(seg::c00[cur]) + 1; // i = 0：下标偶、b_0 = 0
            long long c1 = seg::c01[cur];
            long long c2 = seg::c10[cur];
            long long c3 = seg::c11[cur];
            long long pairs = (c0 % MOD) * (c1 % MOD) % MOD;
            pairs = (pairs + (c2 % MOD) * (c3 % MOD) % MOD) % MOD;
            long long w = static_cast<long long>(parW[v]) % MOD;
            ans = (ans + w * pairs) % MOD;
            rt[par[v]] = seg::mg(rt[par[v]], rt[v], 1, m);
            rt[v] = 0;
        }
    }

    std::printf("%lld\n", ans % MOD);
    return 0;
}
