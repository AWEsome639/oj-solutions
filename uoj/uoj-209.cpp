// UOJ #209  【UER #6】票数统计
// 题意：n 个人依次投票，每人投 0/1。m 个条件 (x_i,y_i)：
//   A_i: 前 x_i 人中恰有 y_i 个 1      <=>  S[x_i] = y_i
//   B_i: 后 y_i 人中恰有 x_i 个 1      <=>  S[n-y_i] = s - x_i ,  s = 总 1 数
// 至少一句成立，求满足全部 m 个条件的 0/1 序列数 mod 998244353。
//
// 关键化简（模型）：
//   1) A_i 需要 y_i <= x_i；B_i 需要 x_i <= y_i。
//      故 x_i > y_i 时只有 A_i 可能成立，x_i < y_i 时只有 B_i 可能成立。
//      x_i == y_i == t 时两句都退化为“全 1 段”：
//         A_t: 前 t 位全 1  <=>  L >= t   (L = 前缀连续 1 的长度)
//         B_t: 后 t 位全 1  <=>  R >= t   (R = 后缀连续 1 的长度)
//   2) 多个对角条件 t 的“或”塌缩成一条阈值：全部成立
//         <=> (L >= T) 或 (R >= T),  T = max{t}
//      因为 L>=T 自动满足所有 t<=T；否则必须 R>=T。
//      再由容斥： = [S[T]=T] + [S[n-T]=s-T] - [两者同时]。
//   3) 固定 s 后所有条件都变成“某个前缀位置等于某个值”的点约束。
//      点约束集可数：按位置排序后 值单调不减且 0 <= delta <= 位置差，
//      方案数 = ∏ C(pos_{j+1}-pos_j, v_{j+1}-v_j)（含 (0,0) 与 (n,s) 两端点）。
//   4) 枚举 s = 0..n：答案 = Σ_s (N1 + N2 - N3)（无对角条件时只有 N1）。
//
// 复杂度：O(n * (m + |D|)) 每组；n<=5000, m<=1000, T<=5。
#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <vector>
#include <algorithm>

static const int MOD = 998244353;

// kind 0: value = param ; kind 1: value = s - param
struct Entry {
    int pos, kind, param, mask;
};

static std::vector<int> fact_, invfact_;

static long long powMod(long long b, long long e) {
    long long r = 1 % MOD;
    b %= MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

static void initFact(int upTo) {
    if (upTo < 1) upTo = 1;
    fact_.assign(upTo + 1, 1);
    invfact_.assign(upTo + 1, 1);
    for (int i = 1; i <= upTo; i++) fact_[i] = (long long)fact_[i - 1] * i % MOD;
    invfact_[upTo] = (int)powMod(fact_[upTo], MOD - 2);
    for (int i = upTo; i >= 1; i--) invfact_[i - 1] = (long long)invfact_[i] * i % MOD;
}

static inline int binom(int n, int k) {
    if (n < 0 || k < 0 || k > n) return 0;
    assert(n <= (int)fact_.size() - 1);
    return (int)((long long)fact_[n] * invfact_[k] % MOD * invfact_[n - k] % MOD);
}

// 数出：总 1 数为 s、且穿过 e 中 mask 选中的全部点约束的 0/1 序列数。
static int countTerm(const std::vector<Entry> &e, int n, int s, int mask) {
    long long res = 1;
    int prevPos = 0, prevVal = 0;  // S[0] = 0
    for (size_t i = 0; i < e.size(); i++) {
        const Entry &en = e[i];
        if (!(en.mask & mask)) continue;
        int v = (en.kind == 0) ? en.param : s - en.param;
        assert(v >= -n && v <= 2 * n);
        if (en.pos == prevPos) {  // 同一位置多条约束：值必须相等
            if (v != prevVal) return 0;
            continue;
        }
        assert(en.pos > prevPos);
        int gap = en.pos - prevPos, delta = v - prevVal;
        if (delta < 0 || delta > gap) return 0;
        res = res * binom(gap, delta) % MOD;
        prevPos = en.pos;
        prevVal = v;
    }
    int gap = n - prevPos, delta = s - prevVal;
    if (delta < 0 || delta > gap) return 0;
    return (int)(res * binom(gap, delta) % MOD);
}

// 单组求解
int solveOne(int n, const std::vector<std::pair<int, int> > &q) {
    std::vector<Entry> ents;
    int T = 0;          // 对角条件的最大 t
    int lowerS = 0;     // s 的可行下界（必要条件，仅用于剪枝）
    int upperS = n;     // s 的可行上界
    for (size_t i = 0; i < q.size(); i++) {
        int x = q[i].first, y = q[i].second;
        if (x > y) {                     // 仅 A 可能：S[x] = y
            Entry e;
            e.pos = x; e.kind = 0; e.param = y; e.mask = 7;
            ents.push_back(e);
            if (y > lowerS) lowerS = y;  // y = S[x] <= S[n] = s
        } else if (x < y) {              // 仅 B 可能：S[n-y] = s - x
            Entry e;
            e.pos = n - y; e.kind = 1; e.param = x; e.mask = 7;
            ents.push_back(e);
            if (x > lowerS) lowerS = x;              // s - x = S[n-y] >= 0
            if (n - y + x < upperS) upperS = n - y + x;  // S[n-y] <= n-y
        } else {                         // x == y == t：全 1 段阈值
            if (x > T) T = x;            // t = 0 恒真，忽略
        }
    }
    if (lowerS < 0) lowerS = 0;
    if (upperS > n) upperS = n;

    int termCount = 1;
    if (T > 0) {
        Entry a;                     // [S[T] = T]        -> L >= T
        a.pos = T; a.kind = 0; a.param = T; a.mask = 1 | 4;
        ents.push_back(a);
        Entry b;                     // [S[n-T] = s - T]  -> R >= T
        b.pos = n - T; b.kind = 1; b.param = T; b.mask = 2 | 4;
        ents.push_back(b);
        termCount = 3;
    }
    std::sort(ents.begin(), ents.end(),
              [](const Entry &p, const Entry &r) { return p.pos < r.pos; });
    assert((int)ents.size() <= 1002);

    long long total = 0;
    for (int s = lowerS; s <= upperS; s++) {
        long long cur;
        if (termCount == 1) {
            cur = countTerm(ents, n, s, 1);
        } else {
            // [L>=T] + [R>=T] - [both]
            cur = countTerm(ents, n, s, 1);
            cur += countTerm(ents, n, s, 2);
            cur -= countTerm(ents, n, s, 4);
            cur %= MOD;
            if (cur < 0) cur += MOD;
        }
        total += cur;
        if (total >= MOD) total -= MOD;
    }
    return (int)total;
}

int main() {
    int Tc;
    if (scanf("%d", &Tc) != 1) return 0;
    // 硬约束：超限直接 abort
    if (Tc < 1 || Tc > 5) abort();

    std::vector<int> ns(Tc), ms(Tc);
    std::vector<std::vector<std::pair<int, int> > > qs(Tc);
    int maxN = 1;
    for (int t = 0; t < Tc; t++) {
        int n, m;
        if (scanf("%d %d", &n, &m) != 2) abort();
        if (n < 1 || n > 5000) abort();   // 题面限制 n <= 5000
        if (m < 0 || m > 1000) abort();   // 题面限制 m <= 1000
        ns[t] = n; ms[t] = m;
        qs[t].resize(m);
        for (int i = 0; i < m; i++) {
            int x, y;
            if (scanf("%d %d", &x, &y) != 2) abort();
            if (x < 0 || x > n || y < 0 || y > n) abort();
            qs[t][i] = std::make_pair(x, y);
        }
        if (n > maxN) maxN = n;
    }
    initFact(maxN);

    for (int t = 0; t < Tc; t++)
        printf("%d\n", solveOne(ns[t], qs[t]));
    return 0;
}
