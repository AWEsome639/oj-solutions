// LOJ-577 「LibreOJ NOI Round #2」简单算术
// 求 [x^k] A(x)^m mod p（p 质数, p<=50, m,k<=1e18）
// 做法：p 特征下 Frobenius：A(x)^p = A(x^p)，把 m 按 p 进制拆开
//   m = sum m_i p^i  =>  A(x)^m = prod_i A(x^{p^i})^{m_i}
// 记预计算的 coeff[e][t] = [x^t] A(x)^e（e < p，度数 <= n*e）。
// 逐位做「带进位」的数位 DP：让 Σ t_i p^i = k，进位 c 表示低位的和向高位产生的增量，
//   c_out = (t + c - k_i)/p，状态数 O(n)，每位代价 O(n * n(p-1)/p)。
// 复杂度 O(p*n^2*p + T * log_p(m) * n^2)，完全覆盖全量数据。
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
typedef long long ll;

int main() {
    int n;
    long long p;
    if (scanf("%d %lld", &n, &p) != 2) return 0;
    int P = (int)p;
    vector<int> A(n + 1);
    for (int i = 0; i <= n; i++) { long long v; scanf("%lld", &v); A[i] = (int)(v % p); }

    // coeff[e] = A(x)^e 截断（e = 0..p-1），度数 <= n*e
    vector<vector<int>> coeff(P);
    coeff[0] = {1 % P};
    for (int e = 1; e < P; e++) {
        int degPrev = (int)coeff[e - 1].size() - 1;
        int degCur = min(n * e, n * (e - 1) + n);
        vector<int> cur(degCur + 1, 0);
        for (int i = 0; i <= degPrev; i++) {
            if (!coeff[e - 1][i]) continue;
            for (int j = 0; j <= n && i + j <= degCur; j++) {
                if (!A[j]) continue;
                cur[i + j] = (cur[i + j] + (ll)coeff[e - 1][i] * A[j]) % P;
            }
        }
        coeff[e] = move(cur);
    }

    const int CMAX = n + 3;      // 进位上界：c_out <= (n(p-1)+CMAX)/p <= CMAX
    const int L = 64;            // p^64 > 1e18 且足以让进位归零

    int T;
    scanf("%d", &T);
    while (T--) {
        long long m, k;
        scanf("%lld %lld", &m, &k);
        if (k > (long long)n * m) { printf("0\n"); continue; }
        vector<int> md, kd;
        long long mm = m, kk = k;
        while (mm || kk) { md.push_back((int)(mm % p)); kd.push_back((int)(kk % p)); mm /= p; kk /= p; }
        md.resize(L, 0); kd.resize(L, 0);
        vector<int> dp(CMAX + 1, 0), ndp(CMAX + 1, 0);
        dp[0] = 1;
        for (int i = 0; i < L; i++) {
            int mi = md[i], ki = kd[i];
            fill(ndp.begin(), ndp.end(), 0);
            const vector<int>& cf = coeff[mi];
            int deg = (int)cf.size() - 1;
            for (int c = 0; c <= CMAX; c++) {
                if (!dp[c]) continue;
                int r = ((ki - c) % P + P) % P;          // 需要的 t mod p
                int q = (r + c - ki) / P;                // 整除，可能为负
                for (int s = 0;; s++) {
                    int t = r + s * P;
                    if (t > deg) break;
                    int co = q + s;
                    if (co < 0) continue;
                    if (co > CMAX) break;
                    ndp[co] = (int)((ndp[co] + (ll)dp[c] * cf[t]) % P);
                }
            }
            dp.swap(ndp);
        }
        printf("%d\n", dp[0] % P);
    }
    return 0;
}
