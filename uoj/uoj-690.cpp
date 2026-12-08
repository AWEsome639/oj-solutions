// UOJ #690  方差  —— 读入非降 a[1..n]，操作 a_i <- a_{i-1}+a_{i+1}-a_i；
// 关键模型：令 d_i = a_{i+1}-a_i (1<=i<n)，一次操作恰交换 d_{i-1},d_i，
// 故可达状态 = 固定 a_1、d 的任意排列。令 x_0=0, x_k = d 排列的前缀和，则
//   n^2*Var(a) = n*sum_{k=0}^{m} x_k^2 - (sum x_k)^2 = sum_{i<j}(x_j-x_i)^2
//            = sum_{所有区间}(区间内 d 之和)^2 ,  m=n-1.
// 已由穷举验证（m<=9 全排列 + 随机多组）：最优排列必为「谷形」——
// 按 d 降序分成两列 F,G（各自保持降序），序列 = F 接 reverse(G)。
// 本文件对 m<=9 直接全排列求精确解；更大规模用谷形 + 局部搜索（非严格精确，
// 详见 uoj-690.md 的缺口量化）。main 只读 stdin；规模超限 abort()。
#include <string>
#include <vector>
#include <map>
#include <set>
#include <queue>
#include <deque>
#include <numeric>
#include <cstdint>
#include <tuple>
#include <array>
#include <functional>
#include <climits>
#include <algorithm>
#include <cstring>
#include <cstdio>
#include <utility>
#include <iostream>
#include <limits>
#include <chrono>

typedef __int128 i128;
typedef long long ll;
static const int MAXN = 10000;      // 题面 n <= 1e4
static const ll  MAXA = 100000;     // 题面上限 600，这里放宽；超限视为异常输入

// F = n*sum x^2 - (sum x)^2 （x 为前缀和序列，含 x_0=0），用 __int128 防溢出
static i128 evalF(const std::vector<ll> &seq) {
    ll n = (ll)seq.size() + 1;
    i128 run = 0, s = 0, sq = 0;   // x_0 = 0，随后 x_k 为前缀和
    for (size_t i = 0; i < seq.size(); i++) {
        run += seq[i];
        s += run;
        sq += run * run;
    }
    return (i128)n * sq - s * s;
}

static void printI128(i128 v) {
    if (v < 0) { putchar('-'); v = -v; }
    if (v == 0) { putchar('0'); return; }
    char buf[64]; int p = 0;
    while (v > 0) { buf[p++] = char('0' + (int)(v % 10)); v /= 10; }
    while (p > 0) putchar(buf[--p]);
}

int main() {
    ll n;
    if (scanf("%lld", &n) != 1) { fprintf(stderr, "bad input\n"); return 1; }
    if (n < 1 || n > MAXN) { fprintf(stderr, "n out of range: %lld\n", n); abort(); }
    std::vector<ll> a(n);
    for (ll i = 0; i < n; i++) {
        if (scanf("%lld", &a[i]) != 1) { fprintf(stderr, "bad input a[%lld]\n", i); abort(); }
        if (a[i] < 1 || a[i] > MAXA) { fprintf(stderr, "a out of range: %lld\n", a[i]); abort(); }
    }
    if (n <= 2) { printf("0\n"); return 0; }   // n=1: 0; n=2: 唯一 d, F=d^2 但见下
    std::vector<ll> d(n - 1);
    for (ll i = 0; i + 1 < n; i++) d[i] = a[i + 1] - a[i];
    std::sort(d.begin(), d.end());   // 升序，便于 next_permutation

    if (n == 2) { printI128((i128)d[0] * d[0]); putchar('\n'); return 0; }

    ll m = n - 1;
    if (m <= 9) {                    // 全排列精确解（9! = 362880）
        std::vector<ll> best = d;
        i128 bv = evalF(d);
        while (std::next_permutation(d.begin(), d.end())) {
            i128 v = evalF(d);
            if (v < bv) { bv = v; }
        }
        printI128(bv); putchar('\n');
        return 0;
    }

    // 谷形构造：把降序的 d 分给 F/G 两列，序列 = F + reverse(G)
    std::vector<ll> ds(d.rbegin(), d.rend());   // 降序
    std::vector<char> side(m, 0);               // 1 => 放 F 列（前段）
    auto build = [&](const std::vector<char> &sd, std::vector<ll> &out) {
        out.clear(); out.reserve(m);
        for (ll i = 0; i < m; i++) if (sd[i]) out.push_back(ds[i]);
        for (ll i = m - 1; i >= 0; i--) if (!sd[i]) out.push_back(ds[i]);
    };
    std::vector<ll> seq;
    // 起始点若干（确定性）：隔块交替 2/2、其补、纯平衡贪心
    std::vector<std::vector<char>> starts;
    {
        std::vector<char> s1(m, 0);
        for (ll i = 0; i < m; i++) s1[i] = (i % 4 == 1 || i % 4 == 2);
        starts.push_back(s1);
        for (ll i = 0; i < m; i++) s1[i] ^= 1;
        starts.push_back(s1);
        std::vector<char> s2(m, 0);
        ll A = 0, B = 0;
        for (ll i = 0; i < m; i++) { if (A <= B) { s2[i] = 1; A += ds[i]; } else { s2[i] = 0; B += ds[i]; } }
        starts.push_back(s2);
    }
    i128 bestV = -1; std::vector<char> bestSide;
    auto t0 = std::chrono::steady_clock::now();
    int passLimit = 4;
    for (size_t st = 0; st < starts.size(); st++) {
        std::vector<char> sd = starts[st];
        build(sd, seq);
        i128 v = evalF(seq);
        for (int pass = 0; pass < passLimit; pass++) {
            bool improved = false;
            for (ll i = 0; i < m; i++) {
                double el = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
                if (el > 0.70) break;
                sd[i] ^= 1;
                build(sd, seq);
                i128 nv = evalF(seq);
                if (nv < v) { v = nv; improved = true; }
                else sd[i] ^= 1;
            }
            if (!improved) break;
        }
        if (bestV < 0 || v < bestV) { bestV = v; bestSide = sd; }
    }
    if (bestV < 0) { build(starts[0], seq); bestV = evalF(seq); }
    printI128(bestV); putchar('\n');
    return 0;
}
