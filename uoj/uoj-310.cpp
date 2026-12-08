// UOJ #310 【UNR #2】黎明前的巧克力
// 计数 (E, L) 无序对：E,L 不相交，xor(E) == xor(L)，不同时为空。
// 设 S = E ∪ L，则条件等价于 xor(S) == 0，且给定 S 后每块巧克力有 2 种归属(给 Evan / 给 Lyra)。
// 故答案 = sum_{S: xor(S)=0} 2^{|S|} - 1。
// 这是群代数 (Z_2)^k 上的乘积 prod_i (1 + 2 x^{a_i})，其常数项。
// 用 Walsh-Hadamard 变换：T[mask] = prod_i (1 + 2*(-1)^{popcount(a_i & mask)})
//   = 3^{#even} * (-1)^{#odd}；而 FWHT(cnt)[mask] = #even - #odd = n - 2*#odd。
// 逆变换的常数项 = (1/N) * sum_mask T[mask]（DFT 核对称，只需一次 FWHT + 求和）。
// 模数 998244353（N = 2^k ≤ 2^20 可逆）。

#include <cstdio>
#include <cstdint>
#include <vector>

static const int MOD = 998244353;

static long long mod_pow(long long b, long long e) {
    long long r = 1;
    b %= MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    static char buf[1 << 24];
    std::size_t len = std::fread(buf, 1, sizeof(buf), stdin);

    std::size_t pos = 0;
    auto next_int = [&]() -> int {
        while (pos < len && (buf[pos] < '0' || buf[pos] > '9')) ++pos;
        int v = 0;
        while (pos < len && buf[pos] >= '0' && buf[pos] <= '9') {
            v = v * 10 + (buf[pos] - '0');
            ++pos;
        }
        return v;
    };

    int n = next_int();
    if (n <= 0) {
        std::printf("0\n");
        return 0;
    }

    std::vector<int> a(static_cast<std::size_t>(n));
    int maxa = 0;
    for (int i = 0; i < n; ++i) {
        a[static_cast<std::size_t>(i)] = next_int();
        if (a[static_cast<std::size_t>(i)] > maxa) maxa = a[static_cast<std::size_t>(i)];
    }

    int k = 0;
    while ((1 << k) <= maxa) ++k;      // 2^k > maxa；maxa == 0 时 k = 0, size = 1
    int size = 1 << k;

    std::vector<int> f(static_cast<std::size_t>(size), 0);
    for (int i = 0; i < n; ++i) ++f[static_cast<std::size_t>(a[static_cast<std::size_t>(i)])];

    // 整数域上的 FWHT：|中间值| <= n <= 1e6，不会溢出 int
    for (int h = 1; h < size; h <<= 1) {
        for (int i = 0; i < size; i += (h << 1)) {
            for (int j = 0; j < h; ++j) {
                int u = f[static_cast<std::size_t>(i + j)];
                int v = f[static_cast<std::size_t>(i + j + h)];
                f[static_cast<std::size_t>(i + j)] = u + v;
                f[static_cast<std::size_t>(i + j + h)] = u - v;
            }
        }
    }

    std::vector<int> p3(static_cast<std::size_t>(n) + 1);
    p3[0] = 1;
    for (int i = 1; i <= n; ++i)
        p3[static_cast<std::size_t>(i)] = static_cast<int>(3LL * p3[static_cast<std::size_t>(i - 1)] % MOD);

    long long acc = 0;
    for (int mask = 0; mask < size; ++mask) {
        int diff = f[static_cast<std::size_t>(mask)];   // #even - #odd
        int even = (n + diff) >> 1;
        int odd  = (n - diff) >> 1;
        int term = p3[static_cast<std::size_t>(even)];
        if (odd & 1) term = MOD - term;                 // term < MOD，故 MOD-term 仍在 [0,MOD)
        acc += term;
        if (acc >= MOD) acc -= MOD;
    }

    long long inv_size = mod_pow(size, MOD - 2);
    long long ans = (acc % MOD) * inv_size % MOD;
    ans = (ans - 1 + MOD) % MOD;
    std::printf("%lld\n", ans);
    return 0;
}
