// LOJ 10185 「一本通 5.6 例 2」任务安排 2   (IOI 2002 / TYVJ 1098)
// 经典分批加工 + 斜率优化（凸包）：
//   把每批的耗时（S + 该批 T 之和）记到“该批及之后所有任务”头上，
//   得 dp[i] = min_{j<i} { dp[j] + (S + sumT[i] - sumT[j]) * (sumC[N] - sumC[j]) }
//   展开后对 j 是直线：斜率 -sumC[j]（严格递减），截距 dp[j] - S*sumC[j]
//                               - sumT[j]*sumC[N] + sumT[j]*sumC[j]
//   查询点 x = sumT[i]（严格递增），单调队列维护下凸壳，O(N)。
#include <cstdio>
#include <vector>
using namespace std;

typedef long long ll;

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    ll S;
    if (scanf("%lld", &S) != 1) return 0;

    vector<ll> sumT(N + 1, 0), sumC(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        ll t, c;
        if (scanf("%lld %lld", &t, &c) != 2) return 0;
        sumT[i] = sumT[i - 1] + t;
        sumC[i] = sumC[i - 1] + c;
    }
    const ll Ctot = sumC[N];

    vector<ll> dp(N + 1, 0);
    // 单调队列存直线 y = m*x + b
    vector<ll> qm(N + 1), qb(N + 1);
    int head = 0, tail = 0;

    // 加入斜率 m（严格递减）、截距 b
    auto addLine = [&](ll m, ll b) {
        while (tail - head >= 2) {
            // l1 = q[tail-2], l2 = q[tail-1], l3 = 新线；m1 > m2 > m3
            ll m1 = qm[tail - 2], b1 = qb[tail - 2];
            ll m2 = qm[tail - 1], b2 = qb[tail - 1];
            __int128 lhs = (__int128)(b - b1) * (m1 - m2);
            __int128 rhs = (__int128)(b2 - b1) * (m1 - m);
            if (lhs <= rhs) tail--;   // l2 被 l1、l3 夹住，无用
            else break;
        }
        qm[tail] = m; qb[tail] = b; tail++;
    };
    // 查询 x（严格递增）处的最小值，弹掉已不可能最优的队首
    auto query = [&](ll x) {
        while (tail - head >= 2) {
            ll v0 = qm[head] * x + qb[head];
            ll v1 = qm[head + 1] * x + qb[head + 1];
            if (v0 >= v1) head++;
            else break;
        }
        return qm[head] * x + qb[head];
    };

    const ll base = S * Ctot;
    // j = 0 的初始直线
    addLine(0, 0);   // m = -sumC[0] = 0, b = dp[0] - S*0 - 0 + 0 = 0
    for (int i = 1; i <= N; i++) {
        dp[i] = base + sumT[i] * Ctot + query(sumT[i]);
        ll m = -sumC[i];
        ll b = dp[i] - S * sumC[i] - sumT[i] * Ctot + sumT[i] * sumC[i];
        addLine(m, b);
    }
    printf("%lld\n", dp[N]);
    return 0;
}
