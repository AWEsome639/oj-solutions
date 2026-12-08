// UOJ #140 【UER #4】被粉碎的数字
// 统计 x in [1,R] 满足 f(x) == f(k*x)，f = 十进制各位数字之和。
// R <= 1e18, k < 1000, 1s / 256MB.
//
// 做法：低位到高位的乘法 digit-DP。
//   逐位从 x 的最低位乘 k，进位数 c 自动生成 k*x 的对应位：
//     pos i:  t = k*d_i + c_in,  p_i = t % 10,  c_out = t / 10
//   同时维护 bal = sum(d_j) - sum(p_j)  (j < i)，终态要求 bal == digitsum(c_out)。
//   x <= R 的约束用「比较关系」状态：从低位往高位扫时，最高一个不同的位置决
//   定大小，所以 rel in {相等, 小, 大} 在扫的过程中可直接覆盖更新，可合成。
//   最终取 rel in {相等, 小}；x=0 也被计入，减 1。

#include <cstdio>
#include <cstring>

// k < 1000 时进位上界为 k（不动点 c = 9k/9），下标 0..k，留余量。
static const int MAXC = 1002;  // 进位状态数
static const int BALN = 401;   // bal in [-200,200]，偏置 OFF
static const int OFF = 200;

static long long cur[MAXC][3][BALN];
static long long nxt[MAXC][3][BALN];

#ifdef CHECK_BOUNDS
static long long oob_carry = 0;   // 进位下标越界次数
static long long oob_bal = 0;     // bal 下标越界次数
static long long max_carry_seen = 0;
static long long bad_digit = 0;   // 出现非法数字（>9）
#endif

int main() {
    long long R = 0;
    int k = 0;
    if (scanf("%lld %d", &R, &k) != 2) return 1;

    // R 的各位，dig[0] 为最低位
    int dig[24];
    int D = 0;
    {
        long long t = R;
        while (t > 0) { dig[D++] = (int)(t % 10); t /= 10; }
    }
    if (D == 0) { printf("0\n"); return 0; }  // R == 0（题面保证不会出现）

    // k == 1 时 f(x)=f(x) 恒成立，答案就是 R（也走通用 DP，此处仅作快路）
    if (k == 1) { printf("%lld\n", R); return 0; }

    memset(cur, 0, sizeof(cur));
    cur[0][0][OFF] = 1;  // carry=0, rel=等于, bal=0

    for (int i = 0; i < D; i++) {
        memset(nxt, 0, sizeof(nxt));
        const int r = dig[i];
        for (int c = 0; c <= k; c++) {
            // 该进位层是否全零，快速跳过
            int any = 0;
            for (int rl = 0; rl < 3 && !any; rl++)
                for (int b = 0; b < BALN; b++)
                    if (cur[c][rl][b]) { any = 1; break; }
            if (!any) continue;
            for (int d = 0; d <= 9; d++) {
                const int t = k * d + c;
                const int nc = t / 10;      // 新进位（<= k）
                const int delta = d - (t % 10);
#ifdef CHECK_BOUNDS
                if (nc < 0 || nc > k) oob_carry++;
                if (nc > max_carry_seen) max_carry_seen = nc;
#else
                if (nc > k) continue;       // 理论上不会发生
#endif
                // 关系状态迁移：d 与 r 相等则保持；否则被本层覆盖
                int map3[3];
                if (d == r) { map3[0] = 0; map3[1] = 1; map3[2] = 2; }
                else if (d < r) { map3[0] = 1; map3[1] = 1; map3[2] = 1; }
                else { map3[0] = 2; map3[1] = 2; map3[2] = 2; }
                for (int rl = 0; rl < 3; rl++) {
                    const int nr = map3[rl];
                    const long long *src = cur[c][rl];
                    long long *dst = nxt[nc][nr];
                    if (delta >= 0) {
                        const int hi = BALN - delta;
                        for (int b = 0; b < hi; b++) {
                            long long v = src[b];
                            if (v) dst[b + delta] += v;
                        }
#ifdef CHECK_BOUNDS
                        for (int b = hi; b < BALN; b++) if (src[b]) oob_bal++;
#endif
                    } else {
                        const int lo = -delta;
                        for (int b = lo; b < BALN; b++) {
                            long long v = src[b];
                            if (v) dst[b + delta] += v;
                        }
#ifdef CHECK_BOUNDS
                        for (int b = 0; b < lo; b++) if (src[b]) oob_bal++;
#endif
                    }
                }
            }
        }
        memcpy(cur, nxt, sizeof(cur));
    }

    // 终态：余下进位 c 的高位数字和计入 f(k*x)
    static int ds[MAXC];
    for (int c = 0; c < MAXC; c++) { int s = 0, t = c; while (t) { s += t % 10; t /= 10; } ds[c] = s; }

    long long ans = 0;
    for (int c = 0; c <= k; c++) {
        const int need = OFF + ds[c];   // 需要 bal == digitsum(c)
        if (need < 0 || need >= BALN) continue;
        ans += cur[c][0][need];         // rel = 等于
        ans += cur[c][1][need];         // rel = 小
    }
    ans -= 1;  // 去掉 x = 0

#ifdef CHECK_BOUNDS
    fprintf(stderr, "OOB carry=%lld bal=%lld bad_digit=%lld max_carry=%lld D=%d\n",
            oob_carry, oob_bal, bad_digit, max_carry_seen, D);
#endif
    printf("%lld\n", ans);
    return 0;
}
