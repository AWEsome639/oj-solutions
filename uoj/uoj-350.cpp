// UOJ #350 新年的XOR
// 构造 [L,R] (1<=L<R<=1e18) 使区间异或和 == n。
// f(m)=0^1^...^m: m%4==0 -> m, ==1 -> 1, ==2 -> m+1, ==3 -> 0; 且 f(m)^f(x) = m..x+1 的异或.
// 区间异或 = f(R) ^ f(L-1). 枚举 x=L-1 与 b=f(x), 令 t=n^b, 按 t 反解 R:
//   t==0 -> R≡3(mod4); t==1 -> R≡1(mod4); t≡0(mod4) -> R=t; t≡3(mod4) -> R=t-1.
// 小 x 覆盖所有 n<=1e18; 另补 b=2^k / 2^k-1 覆盖 n 超过 1e18 的情形, 全部落盘前逐条校验.
#include <cstdio>

typedef unsigned long long u64;

static u64 fx(u64 m) {
    switch ((int)(m & 3ULL)) {
        case 0:  return m;
        case 1:  return 1ULL;
        case 2:  return m + 1ULL;
        default: return 0ULL;
    }
}

static const u64 LIM = 1000000000000000000ULL;

// 尝试 (x, b=f(x)); 成功则打印并返回 1
static int tryOne(u64 n, u64 x, u64 b) {
    if (fx(x) != b) return 0;
    u64 t = n ^ b;
    u64 L = x + 1ULL;
    u64 R;
    if (t == 0ULL) {                       // f(R)=0 => R≡3 (mod 4)
        R = L + 1ULL;
        while ((R & 3ULL) != 3ULL) ++R;
    } else if (t == 1ULL) {                // f(R)=1 => R≡1 (mod 4)
        R = L + 1ULL;
        while ((R & 3ULL) != 1ULL) ++R;
    } else if ((t & 3ULL) == 0ULL) {       // f(R)=R
        R = t;
    } else if ((t & 3ULL) == 3ULL) {       // f(R)=R+1
        R = t - 1ULL;
    } else {
        return 0;                          // t 不可达
    }
    if (L < 1ULL || !(R > L) || R > LIM) return 0;
    if ((fx(R) ^ b) != n) return 0;        // 逐条校验, 不靠"应该对"
    printf("%llu %llu\n", L, R);
    return 1;
}

int main() {
    int tc;
    if (scanf("%d", &tc) != 1) return 0;
    for (int q = 0; q < tc; ++q) {
        u64 n;
        if (scanf("%llu", &n) != 1) break;
        int done = 0;
        // 第一轮: 小 x, L 很小
        for (u64 x = 0; x <= 64ULL && !done; ++x)
            if (tryOne(n, x, fx(x))) done = 1;
        // 第二轮: 大 b, 处理 n 逼近/超过 1e18 时小 x 无解的情形
        if (!done) {
            const int ks[] = {59, 58, 57, 56, 55, 54, 50, 40, 30, 20, 10, 2};
            for (int i = 0; i < (int)(sizeof(ks) / sizeof(ks[0])) && !done; ++i) {
                u64 p = 1ULL << ks[i];
                if (tryOne(n, p, p)) done = 1;          // x=p≡0(mod4), b=p
                if (!done && tryOne(n, p - 1ULL, p)) done = 1; // x=p-1≡2(mod4), b=x+1=p
            }
        }
        // 兜底: 小范围暴搜 (仅当以上全失败, 理论不触发)
        if (!done) {
            for (u64 L = 1ULL; L <= 4000ULL && !done; ++L) {
                u64 cur = L;
                for (u64 R = L + 1ULL; R <= 4000ULL; ++R) {
                    cur ^= R;
                    if (cur == n) { printf("%llu %llu\n", L, R); done = 1; break; }
                }
            }
        }
    }
    return 0;
}
