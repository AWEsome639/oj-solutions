// UOJ #482 【NOI2019】斗主地
// 标准 IO（附件只有 landlords*.in/.ans，无 grader），必须有 main。
//
// 关键结论：一轮「切出前 A 张、从两堆底部按剩余张数比例取牌放到新堆顶部」
// 等价于：从 n 个位置中均匀随机选 A 个位置放原来的前 A 张（各自保持相对顺序），
// 其余位置放原来的后 n-A 张（保持相对顺序），共 C(n,A) 种等可能交错。
//
// 于是新牌堆位置 c 的期望 = E[ 1_{c in S} * f(X+1) + 1_{c not in S} * f(A + c - X) ]，
// 其中 X = |S ∩ [1,c-1]|：c∈S 时 X~Hyp(n-1, A-1, c-1)，c∉S 时 X~Hyp(n-1, A, c-1)。
// 超几何均值对 c 是一次、方差对 c 是二次 => 若 f 是二次多项式，新序列仍是二次多项式。
// 初始 f(i)=i 或 i^2 都是二次多项式 => 每轮用 c=1,2,3 三点的值插值即可，O(1)/轮。
// 复杂度 O(m + Q)，最坏分支（A=1 或 A=n-1）方差取极值，公式对称无特判。
#include <cstdio>
#include <cstdlib>
#include <vector>

typedef unsigned long long ull;
static const ull MOD = 998244353ULL;

static inline ull mulmod(ull a, ull b) { return (a * b) % MOD; }

static ull powmod(ull b, ull e) {
    ull r = 1;
    b %= MOD;
    while (e) {
        if (e & 1ULL) r = mulmod(r, b);
        b = mulmod(b, b);
        e >>= 1;
    }
    return r;
}
static inline ull invmod(ull a) { return powmod(a, MOD - 2); }

struct Reader {
    static const int SZ = 1 << 16;
    char buf[SZ];
    int len, pos;
    Reader() : len(0), pos(0) {}
    inline int gc() {
        if (pos == len) {
            len = (int)fread(buf, 1, SZ, stdin);
            pos = 0;
            if (len <= 0) return -1;
        }
        return (int)(unsigned char)buf[pos++];
    }
    inline int nextInt() {
        int c = gc();
        while (c != -1 && (c < '0' || c > '9')) c = gc();
        int x = 0;
        while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
        return x;
    }
};

int main() {
    Reader rd;
    int n = rd.nextInt(), m = rd.nextInt(), type = rd.nextInt();
    if (n < 1) return 0;
    std::vector<int> cut(m);
    for (int i = 0; i < m; ++i) cut[i] = rd.nextInt();

    const ull invn   = invmod((ull)n % MOD);          // 1/n
    const ull invn1  = invmod((ull)(n - 1) % MOD);    // 1/(n-1)
    const ull invNm1 = invmod((ull)(n - 2) % MOD);    // 1/(n-2)
    const ull invN2  = mulmod(invn1, invn1);
    const ull varfac = mulmod(invN2, invNm1);         // 1/((n-1)^2 (n-2))
    const ull inv2   = (MOD + 1) / 2;
    const ull Nm1    = (ull)(n - 1) % MOD;

    ull pa, pb, pk;                                    // f(x) = pa*x^2 + pb*x + pk
    if (type == 1) { pa = 0; pb = 1; pk = 0; }
    else           { pa = 1; pb = 0; pk = 0; }

    for (int i = 0; i < m; ++i) {
        const int A = cut[i];
        if (A == 0 || A == n) continue;                // 空堆：牌堆不变
        const ull As   = (ull)A % MOD;
        const ull wt1  = mulmod(As, invn);             // P(c in S)   = A/n
        const ull wt2  = mulmod((ull)(n - A) % MOD, invn); // P(c not in S)
        const ull K1   = (ull)(A - 1);
        const ull K2   = As;
        const ull NK1  = (ull)(n - A);                 // (n-1)-(A-1)
        const ull NK2  = (ull)(n - A - 1);             // (n-1)-A
        const ull ab   = (2 * pa + pb) % MOD;
        const ull abc  = (pa + pb + pk) % MOD;
        ull v[3];
        for (int ci = 0; ci < 3; ++ci) {
            const ull d   = (ull)ci;                   // d = c-1
            const ull Nmd = Nm1 - d;                   // (n-1)-d >= 0 (n>=3, d<=2)
            // 情形 1：位置 c 属于 S，取第一堆第 X+1 张
            const ull EX1    = mulmod(mulmod(d, K1), invn1);
            const ull Var1   = mulmod(mulmod(mulmod(mulmod(d, K1), NK1), Nmd), varfac);
            const ull EX1sq  = (Var1 + mulmod(EX1, EX1)) % MOD;
            const ull V1     = (mulmod(pa, EX1sq) + mulmod(ab, EX1) + abc) % MOD;
            // 情形 2：位置 c 不属于 S，取第二堆第 c-X 张（原位置 A+c-X）
            const ull EX2    = mulmod(mulmod(d, K2), invn1);
            const ull Var2   = mulmod(mulmod(mulmod(mulmod(d, K2), NK2), Nmd), varfac);
            const ull EX2sq  = (Var2 + mulmod(EX2, EX2)) % MOD;
            const ull Ac     = (As + (ull)(ci + 1)) % MOD;
            const ull cros   = mulmod(2, mulmod(Ac, EX2)) % MOD;
            const ull Ey2    = (mulmod(Ac, Ac) + 2 * MOD - cros + EX2sq) % MOD;
            const ull Ey     = (Ac + MOD - EX2) % MOD;
            const ull V2     = (mulmod(pa, Ey2) + mulmod(pb, Ey) + pk) % MOD;
            v[ci] = (mulmod(wt1, V1) + mulmod(wt2, V2)) % MOD;
        }
        // Newton 插值：P(c) = v0 + (c-1)d1 + C(c-1,2)d2
        const ull d1 = (v[1] + MOD - v[0]) % MOD;
        const ull d2 = (v[2] + 2 * MOD - (2 * v[1]) % MOD + v[0]) % MOD;
        const ull na = mulmod(d2, inv2);
        const ull nb = (d1 + MOD - mulmod(3, na) % MOD) % MOD;
        const ull nk = (v[0] + 2 * MOD - d1 + d2) % MOD;
        pa = na; pb = nb; pk = nk;
    }

    int Q = rd.nextInt();
    static char obuf[1 << 20];
    int olen = 0;
    for (int qi = 0; qi < Q; ++qi) {
        int c = rd.nextInt();
        ull cc = (ull)c % MOD;
        ull ans = (mulmod(pa, mulmod(cc, cc)) + mulmod(pb, cc) + pk) % MOD;
        // 输出（手工十进制，std::to_string 会拖慢）
        char tmp[24];
        int tl = 0;
        if (ans == 0) tmp[tl++] = '0';
        while (ans) { tmp[tl++] = (char)('0' + (int)(ans % 10)); ans /= 10; }
        if (olen + tl + 1 > (int)sizeof(obuf)) { fwrite(obuf, 1, olen, stdout); olen = 0; }
        while (tl) obuf[olen++] = tmp[--tl];
        obuf[olen++] = '\n';
    }
    if (olen) fwrite(obuf, 1, olen, stdout);
    return 0;
}
