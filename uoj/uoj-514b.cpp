// UOJ #514 【UR #19】通用测评号  —— 修复版（100 分目标）
// 标准 IO，有 main。1 ≤ n ≤ 250, 1 ≤ b < a ≤ 250, mod 998244353。
//
// ── 模型（题面原文核对，逐字）─────────────────────────────────────────────
//   「你每次会等概率随机选一个没有满的燃料舱，并且在其中放入 1 单位的燃料，
//     直至所有燃料舱均包含至少 b 单位的燃料。」
//   「一个燃料舱被填满 a 单位的燃料后，该燃料舱与发动机连接的管道…会坏掉…算一算
//     期望有多少个燃料舱被填满了。」
//   约束原话：「对于所有测试数据，满足 1 ≤ n ≤ 250, 1 ≤ b < a ≤ 250。」
//   ⇒ 是严格 b < a（不是 b ≤ a）。所以 a ≤ b 的分支根本不在数据里。
//
// ── 上版 80 分的真因（不是做法错，是数组长度错）───────────────────────────
//   上版把阶乘/逆元表定长成 maxF = (n-1)(b-1) + a + 5，只按「多项式次数」估，
//   却又用同一张 inv[] 去推二项式表 C(n-1,i)（i 跑到 n-1）。
//   b = 1 时 D = (n-1)(b-1) = 0 ⇒ maxF = a+5；于是 n ≥ a+6 时 inv[1..n-1] 越过表尾
//   （vector 越界读 = 未定义行为，读到的是堆上别的数据）⇒ C(n-1,i) 全错。
//   小参数 n≤4,a≤6 永远撞不到（要 n ≥ a+6 ≥ 8），样例也撞不到，所以能过 8 个点。
//   b ≥ 2 时 maxF ≥ (n-1)+a+5 > n-1 恒成立 ⇒ 只有「b=1」那两档（第 4、6 个点）炸，
//   正好 2×10 = 20 分。
//
// ── 做法（数学部分上版是对的，保留）───────────────────────────────────────
//   连续时间等价：每舱一条速率 1 Poisson 过程，第 a 次事件后该舱被移出候选集。
//   「在未满舱中均匀选」＝ 对未满舱取指数竞争 ⇒ 两者同分布。
//   结束时刻 T = max_j X_{j,b}（b < a ⇒ 第 b 次事件一定在移出前发生，冻结不影响它）。
//   舱 1 结束时装满 ⟺ X_{1,a} ≤ T，又 X_{1,b} < X_{1,a}，故
//   P(未满) = P(X_{1,a} > max_{j≥2} X_{j,b}) = E[G(X_{1,a})^{n-1}],
//   G(t) = P(Gamma(b) ≤ t) = 1 - e^{-t}A(t), A(t) = Σ_{k<b} t^k/k!,
//   H = e^{-t}A, I_i = E[H^i] = Σ_m c^{(i)}_m (m+a-1)! / ((a-1)!(i+1)^{m+a}),
//   答案 = n · Σ_{i=1}^{n-1} (-1)^{i+1} C(n-1,i) I_i.
//   A' = A - x^{b-1}/(b-1)!  ⇒ (A^i)' = iA^i - i x^{b-1}A^{i-1}/(b-1)!
//   ⇒ c^{(i)}_M = inv[M]·i·( c^{(i)}_{M-1} - c^{(i-1)}_{M-b}/(b-1)! )，只需上一行。
//   复杂度 O(n²b)，内存 O(nb)。
//
// ── 本版改动 ────────────────────────────────────────────────────────────
//   1) maxF = max(D + a + 5, n + 5)：阶乘表的长度同时覆盖「系数上界」与「二项式下标」。
//   2) b == a 时答案恒为 n（所有舱都要 ≥ b = a，即全部装满）——题面 b<a 排除，
//      仍显式兜住，避免任何越界/除零。
#include <cstdio>
#include <vector>
#include <algorithm>

static const long long MOD = 998244353;

static long long pw(long long base, long long e) {
    long long r = 1; base %= MOD;
    while (e > 0) { if (e & 1) r = r * base % MOD; base = base * base % MOD; e >>= 1; }
    return r;
}

int main() {
    int n, a, b;
    if (scanf("%d %d %d", &n, &a, &b) != 3) return 0;

    // n = 1：单舱只需 ≥ b，永远到不了 a ⇒ 装满舱数恒 0。
    if (n <= 1) { printf("0\n"); return 0; }
    // 题面保证 b < a；b ≥ a 不在数据里，但 b == a 时答案为 n（全部必须装满），显式兜住。
    if (b >= a) { printf("%d\n", n); return 0; }

    int D = (n - 1) * (b - 1);                  // A^{n-1} 的最高次数
    int maxF = std::max(D + a + 5, n + 5);      // ★ 修复点：必须同时 ≥ n（二项式下标）
    std::vector<long long> fact(maxF), invfact(maxF), inv(maxF);
    fact[0] = 1;
    for (int i = 1; i < maxF; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[maxF - 1] = pw(fact[maxF - 1], MOD - 2);
    for (int i = maxF - 2; i >= 0; i--) invfact[i] = invfact[i + 1] * (i + 1) % MOD;
    for (int i = 1; i < maxF; i++) inv[i] = fact[i - 1] * invfact[i] % MOD;   // 1/i

    // C(n-1, i)，i 到 n-1；现在 inv 一定覆盖到 n。
    std::vector<long long> C(n);
    C[0] = 1;
    for (int i = 1; i <= n - 1; i++)
        C[i] = C[i - 1] * ((n - i) % MOD) % MOD * inv[i] % MOD;

    const long long ib = invfact[b - 1];        // 1/(b-1)!
    const long long invFa = invfact[a - 1];     // 1/(a-1)!
    long long total = 0;

    std::vector<long long> prev(1, 1);          // A^0
    for (int i = 1; i <= n - 1; i++) {
        int deg = i * (b - 1);
        std::vector<long long> cur(deg + 1, 0);
        cur[0] = 1;
        const int psz = (int)prev.size();
        for (int M = 1; M <= deg; M++) {
            long long v = cur[M - 1];
            int idx = M - b;
            long long u = (idx >= 0 && idx < psz) ? prev[idx] * ib % MOD : 0;
            long long val = (v - u + MOD) % MOD;
            cur[M] = val * i % MOD * inv[M] % MOD;
        }
        long long r = pw(i + 1, MOD - 2);       // 1/(i+1)
        long long rpow = pw(r, a);              // (1/(i+1))^{m+a}, m=0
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
    printf("%lld\n", total * n % MOD);
    return 0;
}
