// LibreOJ #10129 「一本通 4.3 练习 3」维护序列
// 原题：AHOI 2009
// 线段树维护区间乘 + 区间加 + 区间求和（模 P）
// C++14，无 std::gcd/lcm/clamp/optional
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

// ---------------------------------------------------------------
// 一、lazy 标记的表示与复合顺序（自行推导）
//
// 约定标记对 (m, a) 表示待下推的变换：
//         x  ->  x * m + a        (先乘后加)
// 即“标记本身”是函数 f(x) = m*x + a。
//
// 设节点上已有挂起变换 f1(x) = m1*x + a1，
// 现在又来一次整体变换 f2(x) = m2*x + a2（作用于整段），
// 实际效果是二者的复合 f2 ∘ f1：
//
//   f2(f1(x)) = m2*(m1*x + a1) + a2
//             = (m1*m2) * x + (a1*m2 + a2)
//
// 所以新标记：
//         m' = m1 * m2
//         a' = a1 * m2 + a2
//
// 结论：标记必须存成“先乘后加”的形式，复合时旧标记整体再乘新 m、
//       再叠加新 a。之所以不能存成“先加后乘” g(x)=(x+a)*m，
//       是因为那样复合需要除以 m2，而 P 是任意正整数（可为合数），
//       乘法没有逆元，无法还原。这就是 (mul,add) 顺序的由来。
//
// 区间长度 len 的节点和：  sum' = sum * m + a * len
// 叶子 len=1 时退化为 sum' = sum*m + a（闭合公式在端点的验算）。
//
// 二、溢出
// P <= 1e9+7 < 2^30。所有量先对 P 取模后都 < 2^30。
//   m1*m2        < 2^60
//   a1*m2 + a2   < 2^60
//   sum*m        < 2^60
//   a*len        < 2^30 * 1e5 < 2^47
// 全部落在 signed 64-bit (9.22e18) 内，中间量一律 ll，不用 int。
// 注意：输入 c 可达 1e9，P 可小于 c，故必须先 c % P（模意义下同余）。
// ---------------------------------------------------------------

static int n, P;
static vector<ll> val;              // 初始数组
static vector<ll> sum_;             // 区间和（mod P）
static vector<ll> lzM, lzA;         // 标记 (m, a)：x -> x*m + a

// 把变换 (m, a) 作用到节点 node（管理长度 len 的区间）
static inline void applyNode(int node, int len, ll m, ll a) {
    sum_[node] = (sum_[node] * m % P + a * len % P) % P;
    // 复合：新标记 = 旧标记 ∘ 新变换  =>  (m1*m2, a1*m2 + a2)
    lzM[node] = lzM[node] * m % P;
    lzA[node] = (lzA[node] * m % P + a) % P;
}

static void build(int node, int l, int r) {
    lzM[node] = 1 % P;
    lzA[node] = 0;
    if (l == r) {
        sum_[node] = val[l] % P;
        return;
    }
    int mid = (l + r) >> 1;
    build(node << 1, l, mid);
    build(node << 1 | 1, mid + 1, r);
    sum_[node] = (sum_[node << 1] + sum_[node << 1 | 1]) % P;
}

static inline void pushDown(int node, int l, int r) {
    if (lzM[node] == 1 % P && lzA[node] == 0) return;
    int mid = (l + r) >> 1;
    applyNode(node << 1, mid - l + 1, lzM[node], lzA[node]);
    applyNode(node << 1 | 1, r - mid, lzM[node], lzA[node]);
    lzM[node] = 1 % P;
    lzA[node] = 0;
}

// 区间乘 c
static void updateMul(int node, int l, int r, int ql, int qr, ll c) {
    if (ql <= l && r <= qr) {
        applyNode(node, r - l + 1, c, 0);
        return;
    }
    pushDown(node, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) updateMul(node << 1, l, mid, ql, qr, c);
    if (qr > mid)  updateMul(node << 1 | 1, mid + 1, r, ql, qr, c);
    sum_[node] = (sum_[node << 1] + sum_[node << 1 | 1]) % P;
}

// 区间加 c
static void updateAdd(int node, int l, int r, int ql, int qr, ll c) {
    if (ql <= l && r <= qr) {
        applyNode(node, r - l + 1, 1 % P, c);
        return;
    }
    pushDown(node, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) updateAdd(node << 1, l, mid, ql, qr, c);
    if (qr > mid)  updateAdd(node << 1 | 1, mid + 1, r, ql, qr, c);
    sum_[node] = (sum_[node << 1] + sum_[node << 1 | 1]) % P;
}

// 区间求和（mod P）
static ll querySum(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return sum_[node];
    pushDown(node, l, r);
    int mid = (l + r) >> 1;
    ll res = 0;
    if (ql <= mid) res += querySum(node << 1, l, mid, ql, qr);
    if (qr > mid)  res += querySum(node << 1 | 1, mid + 1, r, ql, qr);
    return res % P;
}

// ---------------- 快速输入 ----------------
static const int IBUF = 1 << 20;
static char ibuf[IBUF];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, IBUF, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
static inline ll readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    ll x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sgn;
}

int main() {
    n = (int)readInt();
    P = (int)readInt();
    val.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) val[i] = readInt();

    int N4 = n * 4 + 5;
    sum_.assign(N4, 0);
    lzM.assign(N4, 0);
    lzA.assign(N4, 0);

    build(1, 1, n);

    int M = (int)readInt();
    string out;
    out.reserve((size_t)M * 12);
    char buf[32];
    for (int i = 0; i < M; i++) {
        int op = (int)readInt();
        int t = (int)readInt();
        int g = (int)readInt();
        if (op == 3) {
            ll ans = querySum(1, 1, n, t, g);
            int len = snprintf(buf, sizeof(buf), "%lld\n", ans);
            out.append(buf, len);
        } else {
            ll c = readInt() % P;   // c 可达 1e9，P 可更小，先取模
            if (op == 1) updateMul(1, 1, n, t, g, c);
            else         updateAdd(1, 1, n, t, g, c);
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
