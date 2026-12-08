// P1611 循环的数字：枚举 n ∈ [A,B]，把 n 的所有「首尾循环位移」中
// 满足「不以 0 开头、> n、≤ B」的去重计数（每对只算一次，因为要求 n ≤ m）
#include <cstdio>
#include <cstring>
static char s[16], r[16];
static long long cand[16];
int main() {
    long long A, B;
    if (scanf("%lld %lld", &A, &B) != 2) return 0;
    long long ans = 0;
    for (long long n = A; n <= B; ++n) {
        int d = snprintf(s, sizeof(s), "%lld", n);
        int cc = 0;
        for (int k = 1; k < d; ++k) {
            for (int i = 0; i < d; ++i) r[i] = s[(k + i) % d];
            r[d] = 0;
            if (r[0] == '0') continue;          // 不能有前导 0
            long long m = 0;
            for (int i = 0; i < d; ++i) m = m * 10 + (r[i] - '0');
            if (m <= n || m > B) continue;
            bool dup = false;
            for (int i = 0; i < cc; ++i) if (cand[i] == m) { dup = true; break; }
            if (!dup) cand[cc++] = m;
        }
        ans += cc;
    }
    printf("%lld\n", ans);
    return 0;
}
