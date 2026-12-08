// UOJ #1004 【UR #32】王之沉淀
// 标准 IO + main。提交口径：见 uoj-1004.md
//
// 已验证正确的模型（见 md）：
//   一年 = 按 R 依次执行 k 次 U/D 冒泡扫；year(p,R,t) 单调不减，答案 t = ceil(T*/k)，
//   其中 T* = 让 p 排好序所需的最少“单次扫”次数（对无限序列 RRRR... 取前缀）。
//   每次扫至少冻结一个元素 ⇒ T* <= n-1 ⇒ 答案落在 [0, n-1]，与输出区间一致。
//
// 本文件的覆盖范围（诚实口径）：
//   [A] q == 0（无 '?'）           : 逐步模拟，精确，但单次扫 O(n)、最坏 O(n^2)
//   [B] R 全 U 或全 D（q 任意）     : 解析式，精确 O(n log n)
//   [C] q <= 14 且 n <= 5000       : 穷举 2^q 个规章逐个模拟，精确
//   [D] 其余                       : 本文件不覆盖 —— 直接 abort()（不输出伪答案）
// 因此这不是满分提交解：#4/#7/#8 这类 n=1e5,k=1000,q 大的点不覆盖。

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;
static const long long MOD = 998244353;

static int n, k;
static string R;
static vector<int> p0;

// ---- 一次 U 扫 / D 扫（就地）----
static inline void passU(vector<int>& p) {
    int c = p[0];
    for (int i = 1; i < n; i++) {
        int b = p[i];
        if (c > b) { p[i - 1] = b; /* c stays */ }
        else { p[i - 1] = c; c = b; }
    }
    p[n - 1] = c;
}
static inline void passD(vector<int>& p) {
    int c = p[n - 1];
    for (int i = n - 2; i >= 0; i--) {
        int b = p[i];
        if (c < b) { p[i + 1] = b; /* c stays */ }
        else { p[i + 1] = c; c = b; }
    }
    p[0] = c;
}

// 从 R 展开出的规章（把 '?' 填好后）跑一整年；返回是否已排好序
static bool runYear(vector<int>& p, const string& rule, vector<int>& target) {
    for (char ch : rule) { if (ch == 'U') passU(p); else passD(p); }
    return p == target;
}

// 一个规章需要的年数（t=0 表示一开始就有序）
static int yearsOf(const string& rule) {
    vector<int> p = p0, target = p0;
    sort(target.begin(), target.end());
    if (p == target) return 0;
    for (int t = 1; t <= n; t++) {
        if (runYear(p, rule, target)) return t;
    }
    return -1; // 理论上不可达（每次扫至少冻结一个元素）
}

// ---- [B] 全 U / 全 D 的解析式 ----
// 全 U：T* = max_v #{u > v 且 u 在 v 左边}
// 全 D：T* = max_v #{u < v 且 u 在 v 右边}
static long long pureYears(bool isU) {
    // 用 BIT 统计
    vector<int> bit(n + 2, 0);
    auto add = [&](int i) { for (; i <= n; i += i & -i) bit[i]++; };
    auto sum = [&](int i) { int s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; };
    long long worst = 0;
    if (isU) { // 左边比它大的个数
        for (int i = 0; i < n; i++) { int v = p0[i]; long long c = i - sum(v); worst = max(worst, c); add(v); }
    } else {   // 右边比它小的个数
        vector<int> tmp(n + 2, 0); bit = tmp;
        for (int i = n - 1; i >= 0; i--) { int v = p0[i]; long long c = sum(v - 1); worst = max(worst, c); add(v); }
    }
    return worst;
}

int main() {
    if (scanf("%d %d", &n, &k) != 2) abort();
    {
        char buf[1100];
        if (scanf("%1099s", buf) != 1) abort();
        R = buf;
    }
    if ((int)R.size() != k) abort();
    p0.resize(n);
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &p0[i]) != 1) abort();
        if (p0[i] < 1 || p0[i] > n) abort();  // 越界检查
    }
    int q = 0;
    for (char ch : R) { if (ch == '?') q++; else if (ch != 'U' && ch != 'D') abort(); }

    vector<long long> cnt(n, 0);
    bool pureU = true, pureD = true, hasQ = (q > 0);
    for (char ch : R) { if (ch == '?' ) { pureU = pureD = false; break; } if (ch != 'U') pureU = false; if (ch != 'D') pureD = false; }

    // [E] k >= n-1：一次扫至少冻结一个元素 ⇒ T* <= n-1 <= k ⇒ 所有规章都是 1 年（或 0 年）
    if (k >= n - 1) {
        vector<int> s = p0;
        sort(s.begin(), s.end());
        long long tot = 1;
        for (int i = 0; i < q; i++) tot = tot * 2 % MOD;
        if (p0 == s) cnt[0] = tot; else cnt[1] = tot;   // n==1 时 n-1==0，只有 0 年
        for (int i = 0; i < n; i++) printf("%lld%c", cnt[i], i + 1 == n ? '\n' : ' ');
        return 0;
    }
    if (!hasQ && (pureU || pureD)) {
        // [B]
        long long T = pureYears(pureU);
        long long t = (T + k - 1) / k;
        if (t >= n) abort();
        cnt[t] = 1;
    } else if (!hasQ) {
        // [A]
        int t = yearsOf(R);
        if (t < 0 || t >= n) abort();
        cnt[t] = 1;
    } else if (q <= 14 && n <= 5000) {
        // [C] 穷举 2^q
        vector<int> qpos;
        for (int i = 0; i < k; i++) if (R[i] == '?') qpos.push_back(i);
        string rule = R;
        int m = (int)qpos.size();
        for (long long mask = 0; mask < (1LL << m); mask++) {
            for (int j = 0; j < m; j++) rule[qpos[j]] = ((mask >> j) & 1) ? 'U' : 'D';
            int t = yearsOf(rule);
            if (t < 0 || t >= n) abort();
            cnt[t]++;
        }
        for (int i = 0; i < n; i++) cnt[i] %= MOD;
    } else {
        fprintf(stderr, "UOJ1004: unsupported case (q=%d, n=%d) -- no full solution in this file\n", q, n);
        abort();
    }

    for (int i = 0; i < n; i++) printf("%lld%c", cnt[i], i + 1 == n ? '\n' : ' ');
    return 0;
}
