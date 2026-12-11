// LOJ-6560 小奇取石子（hzwer 题集）
// 题意：n 堆石子，取不超过 m 堆，要求总石子数不超过 k，求能取到的最大石子数。
// 数据分三组：A(n<=10,k<=1000)、B(n<=20,k<=1e8)、C(n<=200,k<=2500,a_i<=50)。
// 做法（三条互补路径，覆盖全部数据范围）：
//   1) k >= 总石子数 => 直接取最大的 m 堆；
//   2) n <= 20（A/B 组）=> 枚举 2^n 个子集，筛掉堆数 > m 或和 > k 的；
//   3) 否则（C 组）=> bitset 背包：dp[c] 的第 s 位表示「恰好取 c 堆、总和 s」可达，
//      逐堆转移 dp[c] |= dp[c-1] << a[i]，最后在 c<=m、s<=k 中取最大可达 s。
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <iostream>
using namespace std;
typedef unsigned long long ull;
typedef long long ll;
int main() {
    int n, m; ll k;
    if (scanf("%d %d %lld", &n, &m, &k) != 3) return 0;
    vector<ll> a(n);
    ll total = 0;
    for (int i = 0; i < n; i++) { scanf("%lld", &a[i]); total += a[i]; }
    if (k >= total) {                            // 总和不超 k => 取最大的 m 堆
        sort(a.begin(), a.end(), greater<ll>());
        ll s = 0;
        for (int i = 0; i < min(m, n); i++) s += a[i];
        printf("%lld\n", s);
        return 0;
    }
    if (n <= 20) {                               // A/B 组：子集枚举
        ll best = 0;
        for (int mask = 1; mask < (1 << n); mask++) {
            if (__builtin_popcount((unsigned)mask) > m) continue;
            ll s = 0; bool over = false;
            for (int i = 0; i < n; i++) if (mask >> i & 1) {
                s += a[i];
                if (s > k) { over = true; break; }
            }
            if (!over && s > best) best = s;
        }
        printf("%lld\n", best);
        return 0;
    }
    // C 组：bitset 背包
    int cap = (int)min<ll>(k, total);
    int W = cap / 64 + 2;
    vector<vector<ull>> dp(m + 1, vector<ull>(W, 0));
    dp[0][0] = 1ULL;
    for (int i = 0; i < n; i++) {
        int w = (int)a[i];
        if (w > cap) continue;
        int sh = w / 64, bi = w % 64;
        for (int c = m; c >= 1; c--) {
            for (int j = W - 1; j >= 0; j--) {
                ull v = 0;
                if (j - sh >= 0) v |= dp[c - 1][j - sh] << bi;
                if (bi && j - sh - 1 >= 0) v |= dp[c - 1][j - sh - 1] >> (64 - bi);
                dp[c][j] |= v;
            }
        }
    }
    int best = 0;
    for (int c = 0; c <= m; c++)
        for (int b = cap; b >= 0; b--)
            if ((dp[c][b / 64] >> (b % 64)) & 1ULL) { if (b > best) best = b; break; }
    printf("%d\n", best);
    return 0;
}
