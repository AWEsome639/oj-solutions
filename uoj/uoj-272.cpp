// UOJ #272 【清华集训2016】石家庄的工人阶级队伍比较坚强
// 附件只有 ex_stein*.in/.ans（无 *.h + grader.cpp）=> 标准 IO，必须自带 main。
//
// 做法：把 0/1/2（剪刀/石头/布）看成 Z_3 的一位，n = 3^m 人 = 群 G = (Z/3)^m 的元素。
//   第 j 位上 x 赢 y  <=>  x_j - y_j ≡ 1 (mod 3)，
//   x 输 y          <=>  x_j - y_j ≡ 2 (mod 3)，
//   所以 W(x,y)=#1(x-y), L(x,y)=#2(x-y)（逐位三进制差），即
//   b_{u,v} 只依赖 z = x - y 的逐位计数 => 核 g(z) = b_{cnt1(z), cnt2(z)} 是 G 上的卷积核，
//   f_t = f_0 *^{(*t)} g（G 上的 t 重卷积），可用 G 上的 Walsh(Fourier) 变换对角化。
//
// 环：不要求 p 里存在三次单位根。由于题面条件 1/x+1/y=3/p 无解 => 3∤p（若 3|p，取 x=y=2p/3 即可），
//   于是在交换环 R = Z_p[w]/(w^2+w+1) 中 3 可逆，变换矩阵 M=(w^{ij}) 满足 M*conj(M)=3I，可逆，
//   从而 FWT 在 R 上合法；真值在 Z_p 中，w 分量必然抵消（只取实部输出）。
//   R 的元素用 (r,i) 表示 r + i*w，w^2 = -1-w => 乘 w 只需加减，FWT 全程无乘法。
//
// 关键剪枝：g 对数字位置置换不变 => ĝ(k) 只依赖 k 的 (cnt1, cnt2)（多重集被计数<b>决定），
//   故 ĝ(k)^t 只需算 O(m^2) 个（m=12 时 91 个），点积时查表，避免 n log t 次环乘。
// 复杂度 O(n m) 次加减（两次 FWT）+ O(n) 次环乘，n = 3^m <= 531441。

#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <vector>

typedef uint32_t u32;
typedef uint64_t u64;

static u32 P;   // 模数
static int N;   // n = 3^m

static inline u32 addm(u32 a, u32 b) { u32 s = a + b; if (s >= P) s -= P; return s; }
static inline u32 subm(u32 a, u32 b) { return a >= b ? a - b : a + P - b; }

// R = Z_p[w]/(w^2+w+1)，元素 r + i*w
// 正向变换（每一位）：(out_k)_k = sum_j a_j * w^{k j}
//   out0 = a0+a1+a2
//   out1 = a0 + w*a1 + w^2*a2
//   out2 = a0 + w^2*a1 + w*a2
// 其中 w*(r+i w) = -i + (r-i)w ,  w^2*(r+i w) = (i-r) - r*w
// 逆变换每一位为 (1/3) * conj，即 out 的 1、2 号分量互换，最后整体乘 (1/3)^m。
static void fwt(u32 *R, u32 *I, bool inv) {
    for (int s = 1; s < N; s *= 3) {
        int step = 3 * s;
        for (int base = 0; base < N; base += step) {
            u32 *r0 = R + base, *i0 = I + base;
            u32 *r1 = r0 + s,   *i1 = i0 + s;
            u32 *r2 = r1 + s,   *i2 = i1 + s;
            for (int j = 0; j < s; j++) {
                u32 a0r = r0[j], a0i = i0[j];
                u32 a1r = r1[j], a1i = i1[j];
                u32 a2r = r2[j], a2i = i2[j];
                u32 t0r = addm(addm(a0r, a1r), a2r);
                u32 t0i = addm(addm(a0i, a1i), a2i);
                u32 A = addm(a1i, a2r);              // i1 + r2
                u32 B = addm(a1r, a2i);              // r1 + i2
                u32 t1r = subm(addm(a0r, a2i), A);   // r0 - i1 + i2 - r2
                u32 t1i = subm(addm(a0i, a1r), A);   // i0 + r1 - i1 - r2
                u32 t2r = subm(addm(a0r, a1i), B);   // r0 + i1 - r1 - i2
                u32 t2i = subm(addm(a0i, a2r), B);   // i0 - r1 + r2 - i2
                r0[j] = t0r; i0[j] = t0i;
                if (!inv) { r1[j] = t1r; i1[j] = t1i; r2[j] = t2r; i2[j] = t2i; }
                else      { r1[j] = t2r; i1[j] = t2i; r2[j] = t1r; i2[j] = t1i; }
            }
        }
    }
}

// 环乘：3 次模乘  real = ac - bd ,  imag = (a+b)(c+d) - ac - 2bd
static inline void mulm(u32 ar, u32 ai, u32 br, u32 bi, u32 &or_, u32 &oi) {
    u32 ac = (u32)((u64)ar * br % P);
    u32 bd = (u32)((u64)ai * bi % P);
    u32 sb = (u32)((u64)((ar + ai) % P) * ((br + bi) % P) % P);
    or_ = subm(ac, bd);
    // imag = sb - ac - 2bd
    u32 t = subm(sb, ac);
    t = subm(t, bd);
    oi = subm(t, bd);
}

static u32 powm(u32 a, u64 e) {
    u64 r = 1, b = a % P;
    while (e) { if (e & 1) r = r * b % P; b = b * b % P; e >>= 1; }
    return (u32)r;
}

// ---------- 快速 IO ----------
static char *inbuf;
static size_t inpos = 0, inlen = 0;

static inline u32 readU32() {
    while (inpos < inlen && (inbuf[inpos] < '0' || inbuf[inpos] > '9')) inpos++;
    u64 v = 0;
    while (inpos < inlen && inbuf[inpos] >= '0' && inbuf[inpos] <= '9') {
        v = v * 10 + (u64)(inbuf[inpos] - '0'); inpos++;
    }
    return (u32)v;
}

int main() {
    // 读入全部
    {
        FILE *f = stdin;
        size_t cap = 1 << 22, len = 0;
        inbuf = (char *)malloc(cap);
        if (!inbuf) return 1;
        for (;;) {
            if (len + (1 << 20) > cap) { cap <<= 1; inbuf = (char *)realloc(inbuf, cap); if (!inbuf) return 1; }
            size_t got = fread(inbuf + len, 1, cap - len, f);
            if (got == 0) break;
            len += got;
        }
        inlen = len; inpos = 0;
    }

    int m = (int)readU32();
    u64 t = (u64)readU32();   // t <= 1e9
    P = readU32();

    N = 1; for (int i = 0; i < m; i++) N *= 3;

    // p = 1 时所有数恒为 0
    if (P == 1) {
        // 仍需吞掉输入后输出 n 个 0
        std::vector<char> out;
        out.reserve((size_t)N * 2 + 16);
        for (int i = 0; i < N; i++) { out.push_back('0'); out.push_back('\n'); }
        fwrite(out.data(), 1, out.size(), stdout);
        return 0;
    }

    std::vector<u32> DR(N), DI(N, 0), HR(N), HI(N, 0);

    for (int i = 0; i < N; i++) { u32 v = readU32(); v %= P; DR[i] = v; }

    // b[u][v], 0 <= u+v <= m  （按行读，行 1 有 m+1 个，行 2 有 m 个 ...）
    std::vector<u32> B((size_t)(m + 1) * (m + 1), 0);
    for (int u = 0; u <= m; u++) {
        for (int v = 0; v + u <= m; v++) {
            u32 x = readU32(); x %= P;
            B[(size_t)u * (m + 1) + v] = x;
        }
    }

    // 逐位计数 cnt1/cnt2，并构造核 g
    std::vector<unsigned char> c1(N, 0), c2(N, 0);
    for (int k = 1; k < N; k++) {
        int d = k % 3, q = k / 3;
        c1[k] = (unsigned char)(c1[q] + (d == 1));
        c2[k] = (unsigned char)(c2[q] + (d == 2));
    }
    for (int k = 0; k < N; k++) HR[k] = B[(size_t)c1[k] * (m + 1) + c2[k]];

    // 两次变换
    fwt(DR.data(), DI.data(), false);
    fwt(HR.data(), HI.data(), false);

    // g 对位置置换不变 => 变换值只依赖 (cnt1,cnt2)。为每个 (i,j) 取一个代表，算 t 次幂。
    const int W = m + 1;
    std::vector<u32> pR((size_t)W * W, 0), pI((size_t)W * W, 0);
    std::vector<unsigned char> got((size_t)W * W, 0);
    std::vector<int> reps((size_t)W * W, -1);
    for (int k = 0; k < N; k++) {
        size_t idx = (size_t)c1[k] * W + c2[k];
        if (!got[idx]) { got[idx] = 1; reps[idx] = k; }
    }
    for (size_t idx = 0; idx < (size_t)W * W; idx++) {
        if (!got[idx]) continue;
        int k = reps[idx];
        u32 br = HR[k], bi = HI[k];
        // 二进制快速幂（环乘）
        u32 rr = 1, ri = 0;     // 1
        u32 xr = br, xi = bi;
        u64 e = t;
        while (e) {
            if (e & 1) { u32 nr, ni; mulm(rr, ri, xr, xi, nr, ni); rr = nr; ri = ni; }
            e >>= 1;
            if (e) { u32 nr, ni; mulm(xr, xi, xr, xi, nr, ni); xr = nr; xi = ni; }
        }
        pR[idx] = rr; pI[idx] = ri;
    }

    // 点积
    for (int k = 0; k < N; k++) {
        size_t idx = (size_t)c1[k] * W + c2[k];
        u32 ar = DR[k], ai = DI[k];
        u32 nr, ni;
        mulm(ar, ai, pR[idx], pI[idx], nr, ni);
        DR[k] = nr; DI[k] = ni;
    }

    // 逆变换 + 乘 (1/3)^m
    fwt(DR.data(), DI.data(), true);
    // inv3 mod P（g = gcd(3,P) = 1 由题面条件保证）
    {
        long long old_r = 3, r = (long long)P, old_s = 1, s = 0;
        while (r) {
            long long q = old_r / r;
            long long tr = old_r - q * r; old_r = r; r = tr;
            long long ts = old_s - q * s; old_s = s; s = ts;
        }
        long long inv = ((old_s % (long long)P) + P) % P;
        u32 inv3 = (u32)inv;
        u32 fac = powm(inv3, (u64)m);
        if (fac != 1) {
            for (int k = 0; k < N; k++) { DR[k] = (u32)((u64)DR[k] * fac % P); }
        }
    }

    // 输出
    {
        size_t cap = (size_t)N * 12 + 64;
        std::vector<char> out(cap);
        size_t o = 0;
        char tmp[16];
        for (int k = 0; k < N; k++) {
            u32 v = DR[k] % P;
            int len = 0;
            if (v == 0) tmp[len++] = '0';
            else { while (v) { tmp[len++] = (char)('0' + v % 10); v /= 10; } }
            while (len) out[o++] = tmp[--len];
            out[o++] = '\n';
        }
        fwrite(out.data(), 1, o, stdout);
    }
    return 0;
}
