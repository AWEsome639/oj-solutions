// UOJ #514 【UR #19】通用测评号
// 标准 IO（无 .h + grader.cpp，附件仅样例数据）=> 必须有 main
//
// 做法：
//   每次在所有「未满」燃料舱中均匀选一个 +1。等价于连续时间模型：每舱一条速率 1 的
//   Poisson 过程，装满 a 后停止（移出候选集）。第 j 舱第 b 次事件时刻 X_{j,b}，
//   过程结束时刻 T = max_j X_{j,b}。舱 i 结束时被装满 <=> X_{i,a} <= T。
//   故 P(未满) = P(X_{1,a} > max_{j>=2} X_{j,b}) = E[G(X_{1,a})^{n-1}]，
//   其中 G(t)=P(Gamma(b)<=t)=1-e^{-t}A(t)，A(t)=sum_{k<b} t^k/k!。
//   H=e^{-t}A 时 I_i = E[H^i] = (1/(a-1)!)∫e^{-(i+1)t}t^{a-1}A(t)^i dt
//           = sum_m c^(i)_m (m+a-1)! / ((a-1)!(i+1)^{m+a})，c^(i)=[x^m]A^i
//   答案 = n * sum_{i=1}^{n-1} (-1)^{i+1} C(n-1,i) I_i
//
//   A^i 的全部系数用微分递推在 O(n^2 b) 内求出（避免每次重做多项式乘法）：
//     A' = A - x^{b-1}/(b-1)!  =>  (A^i)' = i A^i - i x^{b-1} A^{i-1}/(b-1)!
//     => c^(i)_M = inv[M] * i * ( c^(i)_{M-1} - c^(i-1)_{M-b} / (b-1)! )
//   总复杂度 O(n^2 b) ≈ 1.6e7（n,b<=250）。
#include <cstdio>
#include <vector>

static const long long MOD = 998244353;

static long long pw(long long b, long long e) {
    long long r = 1; b %= MOD;
    while (e > 0) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}

int main() {
    int n, a, b;
    if (scanf("%d %d %d", &n, &a, &b) != 3) return 0;
    if (n <= 1) { printf("0\n"); return 0; }   // n=1：结束时装到 b 单位 < a，永远不会满

    int D = (n - 1) * (b - 1);                 // 最高需要次数
    int maxF = D + a + 5;
    std::vector<long long> fact(maxF), invfact(maxF), inv(maxF);
    fact[0] = 1;
    for (int i = 1; i < maxF; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[maxF - 1] = pw(fact[maxF - 1], MOD - 2);
    for (int i = maxF - 2; i >= 0; i--) invfact[i] = invfact[i + 1] * (i + 1) % MOD;
    for (int i = 1; i < maxF; i++) inv[i] = fact[i - 1] * invfact[i] % MOD;

    std::vector<long long> C(n);               // C(n-1, i)
    C[0] = 1;
    for (int i = 1; i <= n - 1; i++)
        C[i] = C[i - 1] * ((long long)(n - i) % MOD) % MOD * inv[i] % MOD;

    long long ib = invfact[b - 1];             // 1/(b-1)!
    long long invFa = invfact[a - 1];          // 1/(a-1)!
    long long total = 0;
    std::vector<long long> prev(1, 1);          // c^(0) = 1
    for (int i = 1; i <= n - 1; i++) {
        int deg = i * (b - 1);
        std::vector<long long> cur(deg + 1, 0);
        cur[0] = 1;
        int psz = (int)prev.size();
        for (int M = 1; M <= deg; M++) {
            long long v = cur[M - 1];
            int idx = M - b;
            long long u = (idx >= 0 && idx < psz) ? prev[idx] * ib % MOD : 0;
            long long val = (v - u + MOD) % MOD;
            cur[M] = val * i % MOD * inv[M] % MOD;
        }
        long long r = pw(i + 1, MOD - 2);
        long long rpow = pw(r, a);             // r^{m+a} 初值 m=0
        long long I = 0;
        for (int m = 0; m <= deg; m++) {
            long long t = cur[m] * fact[m + a - 1] % MOD * invFa % MOD * rpow % MOD;
            I += t; if (I >= MOD) I -= MOD;
            rpow = rpow * r % MOD;
        }
        long long term = C[i] * I % MOD;
        if (i & 1) { total += term; if (total >= MOD) total -= MOD; }
        else       { total -= term; if (total < 0) total += MOD; }
        prev.swap(cur);
    }
    long long ans = total % MOD * n % MOD;
    printf("%lld\n", ans);
    return 0;
}
