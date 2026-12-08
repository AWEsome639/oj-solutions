// UOJ #213 【UNR #1】争夺圣杯
//
// 题意：对每个 m=1..n，求所有长度 m 的区间最大值的和 S(m)，
//       输出所有 S(m) mod 998244353 的异或和。
//
// 做法：每个元素 a[i] 作为「唯一最大值」被计数——
//   L[i] = i - (左边第一个 >= a[i] 的位置)    （所以左边不能取到它）
//   R[i] = (右边第一个 >  a[i] 的位置) - i    （所以右边不能取到它）
//   那么 a[i] 覆盖的区间为 [l,r]，l∈[i-L+1,i]，r∈[i,i+R-1]。
//   设 t = m-1 为该元素两侧「额外延伸」数，则它被计入的次数
//       F(t) = max(0, min(t+1, p) - max(0, t-q+1)),  p=min(L,R), q=max(L,R)
//   这是个梯形函数（升-平-降），其差分斜率只在 t=p, t=q, t=p+q 处变化，
//   用二阶差分 O(1) 累加，再积分两次即得所有 S(m)。总复杂度 O(n)。
#include <cstdio>
#include <cstring>

static const int MOD = 998244353;
static const int MAXN = 1000005;

static int a[MAXN];
static int stk[MAXN];
static int Ld[MAXN];
static long long s2[MAXN + 5];   // 关于 t 的二阶差分

static char ibuf[1 << 16];
static int ilen = 0, ipos = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}

static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x;
}

int main() {
    int n = readInt();
    if (n <= 0) {
        printf("0\n");
        return 0;
    }
    for (int i = 0; i < n; ++i) a[i] = readInt();

    // 左边第一个 >= a[i]（严格小于才弹出）
    int top = 0;
    for (int i = 0; i < n; ++i) {
        while (top > 0 && a[stk[top - 1]] < a[i]) --top;
        int pg = (top > 0) ? stk[top - 1] : -1;
        Ld[i] = i - pg;
        stk[top++] = i;
    }

    // 右边第一个 > a[i]（小于等于就弹出）
    top = 0;
    for (int i = n - 1; i >= 0; --i) {
        while (top > 0 && a[stk[top - 1]] <= a[i]) --top;
        int ng = (top > 0) ? stk[top - 1] : n;
        int R = ng - i;
        int L = Ld[i];
        int p = (L < R) ? L : R;
        int q = (L < R) ? R : L;
        int c = L + R - 1;
        s2[p] -= a[i];
        s2[q] -= a[i];
        s2[c + 1] += a[i];
        stk[top++] = i;
    }

    long long sum = 0;
    for (int i = 0; i < n; ++i) sum += a[i];
    long long slope = sum % MOD;          // t=0 处斜率总和（每个元素初斜率 +1）
    long long val = sum % MOD;            // t=0：F(0)=1，即 S(1)=sum a[i]
    int ans = (int)val;

    for (int t = 1; t < n; ++t) {
        slope += s2[t] % MOD;
        slope %= MOD;
        if (slope < 0) slope += MOD;
        val += slope;
        val %= MOD;
        if (val < 0) val += MOD;
        ans ^= (int)val;
    }

    printf("%d\n", ans);
    return 0;
}
