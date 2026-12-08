// LOJ-2002 「SDOI2017」序列计数
// 题意：长度 n 的序列，每项 ∈ [1,m]，和是 p 的倍数，且至少有一个质数。答案 mod 20170408。
// n ≤ 1e9, m ≤ 2e7, p ≤ 100。
// 做法：容斥：ans = (全部数的方案数) - (只允许非质数的方案数)。
//   按 mod p 的余数做成环状多项式 (环 Z_p 上的卷积)，用快速幂，每次 O(p^2)。
#include <cstdio>
#include <vector>
using namespace std;

static const long long MOD = 20170408;

int P;

static void mul(const vector<long long>& a, const vector<long long>& b, vector<long long>& c) {
    vector<long long> t((size_t)P, 0);
    for (int i = 0; i < P; i++) {
        if (!a[i]) continue;
        long long ai = a[i];
        for (int j = 0; j < P; j++) {
            if (!b[j]) continue;
            int k = i + j;
            if (k >= P) k -= P;
            t[k] = (t[k] + ai * b[j]) % MOD;
        }
    }
    c.swap(t);
}

static vector<long long> power(vector<long long> base, long long e) {
    vector<long long> res((size_t)P, 0);
    res[0] = 1;
    while (e) {
        if (e & 1) mul(res, base, res);
        e >>= 1;
        if (e) mul(base, base, base);
    }
    return res;
}

int main() {
    long long n;
    int m;
    if (scanf("%lld %d %d", &n, &m, &P) != 3) return 0;

    vector<long long> all((size_t)P, 0), comp((size_t)P, 0);

    // [1,m] 里 mod P == r 的个数
    all[0] = (long long)(m / P);
    for (int r = 1; r < P; r++)
        all[r] = (m >= r) ? (long long)((m - r) / P + 1) : 0;

    // 埃氏筛，标记非质数（1 也算非质数）
    vector<char> isComp((size_t)m + 1, 0);
    if (m >= 1) isComp[1] = 1;
    for (int i = 2; (long long)i * i <= m; i++)
        if (!isComp[i])
            for (long long j = (long long)i * i; j <= m; j += i) isComp[(size_t)j] = 1;

    for (int x = 1; x <= m; x++)
        if (isComp[x]) comp[x % P]++;

    vector<long long> A = power(all, n);
    vector<long long> B = power(comp, n);

    long long ans = (A[0] - B[0]) % MOD;
    if (ans < 0) ans += MOD;
    printf("%lld\n", ans);
    return 0;
}
