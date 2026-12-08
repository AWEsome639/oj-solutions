// LibreOJ #3600 「PA 2021」Od deski do deski
// 题面：长度 n、元素在 [1,m] 的序列，每次删一个「连续、长度 >= 2、两端相等」的区间，
//       问能在若干次操作内删空的序列数，对 1e9+7 取模。n <= 3000, m <= 1e9。
//
// 引理：序列可被删空 <=> 它能划分成若干段，每段长度 >= 2 且首尾相等。
//   <=（充分）：从左往右逐段删；每段轮到时都连续且首尾相等，合法。
//   =>（必要）：对长度归纳。设删掉 a[1] 的那次操作覆盖原下标 [1,k]（a[k]=a[1]，k>=2）。
//       该操作执行前 a[k] 仍在，故任何更早的操作都不能跨越 k（否则会碰到 a[k]），
//       只能整段落在 [1,k] 或 (k,n] 内。于是 a[k+1..n] 先被若干合法操作删掉一些段、
//       再被删空；把这几步提前做，就说明 a[k+1..n] 本身可删空。
//
// 计数（从右往左扫）：
//   g[i] = 后缀 a[i..n] 可删空（g[n+1] = true）
//   S_i  = { c : 存在 k>=i, a[k]=c, g[k+1]=true }
//   则 g[i] = [a[i] ∈ S_{i+1}]，  S_i = S_{i+1} ∪ ({a[i]} 当 g[i+1] 为真)。
//   转移只看 |S| 和 g[i+1]，故状态 (s, p)：
//     a[i] ∈ S（s 种）           : g[i]=true,  s 不变  -> (s,   true)
//     a[i] ∉ S（m-s 种）, p=true : g[i]=false, s+1     -> (s+1, false)
//     a[i] ∉ S（m-s 种）, p=false: g[i]=false, s 不变  -> (s,   false)
//   初值 i=n+1: (s,p)=(0,true)。答案 = 扫完 i=1 后 p=true 的方案数。
//   注意 s 是「S 的大小」的真实上界：s = m 时不存在 ∉S 的元素，故 m-s = 0，不是钳制。
//
// 复杂度：O(n * min(n,m)) 时间，O(n) 空间。乘法最大 1e9 * 3000 < 2^63，用 long long。
// 本文件无 int 移位，无静默 clamp；n=1 自然得 0。

#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;

int main() {
    int n;
    long long m;
    if (scanf("%d %lld", &n, &m) != 2) return 1;

    // d0[s] / d1[s]：处理完 i+1 后，|S_{i+1}| = s，g[i+1] 为 false / true 的方案数
    vector<long long> d0(n + 2, 0), d1(n + 2, 0);
    vector<long long> e0(n + 2, 0), e1(n + 2, 0);
    d1[0] = 1;                                    // i = n+1：S 为空，g[n+1] = true
    int hi = 0;                                   // 当前可能非零的最大 s
    const int sCap = (int)min<long long>(n, m);   // |S| <= min(n, m)

    for (int i = n; i >= 1; --i) {
        fill(e0.begin(), e0.end(), 0);
        fill(e1.begin(), e1.end(), 0);
        for (int s = 0; s <= hi; ++s) {
            if (d0[s] == 0 && d1[s] == 0) continue;
            const long long inS  = s;                                    // a[i] ∈ S
            const long long outS = (s < m) ? (m - (long long)s) : 0;     // a[i] ∉ S
            if (inS) {                                                   // g[i] = true
                long long v = ((d0[s] + d1[s]) % MOD) * (inS % MOD) % MOD;
                e1[s] = (e1[s] + v) % MOD;
            }
            if (outS) {                                                  // g[i] = false
                long long w = outS % MOD;
                e0[s] = (e0[s] + d0[s] % MOD * w) % MOD;                  // p=false：S 不变
                e0[s + 1] = (e0[s + 1] + d1[s] % MOD * w) % MOD;          // p=true ：S 变大
            }
        }
        hi = min(hi + 1, sCap);
        d0.swap(e0);
        d1.swap(e1);
    }

    long long ans = 0;
    for (int s = 0; s <= hi; ++s) ans = (ans + d1[s]) % MOD;  // 要求 g[1] = true
    printf("%lld\n", ans);
    return 0;
}
