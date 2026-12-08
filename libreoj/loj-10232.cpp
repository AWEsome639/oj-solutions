// LOJ #10232 「一本通 6.6 练习 3」车的放置
//
// 棋盘形状（题面配图）：
//   上部矩形：b 行 a 列（左上角）；
//   下部横幅：d 行 (a + c) 列，横跨整个宽度，上块正压在它的最左 a 列之上。
//   等价于 (b + d) 行 (a + c) 列的矩形挖掉右上角 b 行 c 列。
//
// 计数：枚举上部放 i 个互不攻击的车
//   上部方案 = C(a, i) * C(b, i) * i!   （选 i 列、选 i 行、行列配对）
//   下部此时可用列 = a + c - i（要避开上部占掉的 i 列），行数 d，放 j = k - i 个
//   下部方案 = C(a + c - i, j) * C(d, j) * j!
//   ans = Σ_i 上部 * 下部  (mod 100003)
//
// 复杂度 O(a + c + k)，单点求值。
#include <cstdio>
#include <algorithm>

static const int MOD = 100003;   // 100003 为素数，n < MOD，普通阶乘逆元即可
static const int MAXN = 4100;    // a, c, d <= 1000, 故 a + c <= 2000，留足余量

static long long fact[MAXN], inv_fact[MAXN];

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

static long long comb(int n, int r) {
    if (r < 0 || n < 0 || r > n) return 0;
    return fact[n] * inv_fact[r] % MOD * inv_fact[n - r] % MOD;
}

int main() {
    int a = 0, b = 0, c = 0, d = 0, k = 0;
    if (scanf("%d %d %d %d %d", &a, &b, &c, &d, &k) != 5) return 0;
    if (a < 0 || b < 0 || c < 0 || d < 0 || k < 0) return 0;

    int need = a + c;
    if (b > need) need = b;
    if (d > need) need = d;
    need += 2;
    if (need > MAXN) need = MAXN;

    fact[0] = 1;
    for (int i = 1; i <= need; ++i) fact[i] = fact[i - 1] * i % MOD;
    inv_fact[need] = mod_pow(fact[need], MOD - 2);
    for (int i = need; i >= 1; --i) inv_fact[i - 1] = inv_fact[i] * i % MOD;

    const int total_rows = b + d;
    if (k > total_rows || k > a + c) {   // 行或列不够，必然无解（题面保证有解）
        printf("0\n");
        return 0;
    }

    long long ans = 0;
    int hi = std::min(k, std::min(a, b));   // 上部最多 min(a 列, b 行, k) 个
    for (int i = 0; i <= hi; ++i) {
        int j = k - i;                  // 下部放的个数
        int cols = a + c - i;           // 下部可用列数
        if (j > d || j > cols) continue;
        long long top = comb(a, i) * comb(b, i) % MOD * fact[i] % MOD;
        long long bottom = comb(cols, j) * comb(d, j) % MOD * fact[j] % MOD;
        ans = (ans + top * bottom) % MOD;
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
