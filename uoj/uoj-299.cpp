// UOJ #299 【CTSC2017】游戏
// 标准 IO（附件仅 ex_game*.in/.ans，无 .h / grader.cpp）
//
// 记 x_i in {0,1} 表示第 i 局小 R 获胜。
//   P(x_1=1)=p_1, P(x_i=1|x_{i-1}=0)=q_i, P(x_i=1|x_{i-1}=1)=p_i.
// 线段树每个结点（对应位置 i in [2,n]）存两块 2x2：
//   W[a][b] = 转移权重 P(x_i=b | x_{i-1}=a)，若 x_i 已知 c 则另一列清零
//   S[a][b] = W[a][b] * [b==1]                      （x_i 贡献 x_i 本身）
// 合并：W = W1*W2,  S = S1*W2 + W1*S2.
// 根给出整段 [2,n] 的 W(自 x_1 到 x_n)、S(期望累积)。
//   Z   = sum_b (v W)_b,  Num = sum_b (v S)_b + v[1]*sum_b W[1][b]
//   答案 = Num / Z,  v = (1-p_1, p_1) 再按 x_1 的已知情况置零。
// 全程只有加法/乘法，一次除法（最后）；结点合并后整体按最大元缩放，避免下溢。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>

static char *inbuf = 0;
static size_t inpos = 0, inlen = 0;

static inline int readInt() {
    while (inpos < inlen) {
        char c = inbuf[inpos];
        if ((c >= '0' && c <= '9') || c == '-') break;
        ++inpos;
    }
    int s = 1;
    if (inpos < inlen && inbuf[inpos] == '-') { s = -1; ++inpos; }
    long long v = 0;
    while (inpos < inlen && inbuf[inpos] >= '0' && inbuf[inpos] <= '9') {
        v = v * 10 + (inbuf[inpos] - '0');
        ++inpos;
    }
    return (int)(s * v);
}

static inline double readDbl() {
    while (inpos < inlen) {
        char c = inbuf[inpos];
        if ((c >= '0' && c <= '9') || c == '.' || c == '-' || c == '+') break;
        ++inpos;
    }
    char *st = inbuf + inpos, *en = 0;
    double v = strtod(st, &en);
    if (en > st) inpos = (size_t)(en - inbuf);
    return v;
}

// 读一个由字母组成的单词，返回首字母（'a' add / 'd' del）
static inline char readWordFirst() {
    while (inpos < inlen) {
        char c = inbuf[inpos];
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) break;
        ++inpos;
    }
    char c = 0;
    if (inpos < inlen) { c = inbuf[inpos]; }
    while (inpos < inlen) {
        char d = inbuf[inpos];
        if ((d >= 'a' && d <= 'z') || (d >= 'A' && d <= 'Z')) ++inpos;
        else break;
    }
    return c;
}

struct Mat {
    double w00, w01, w10, w11;
    double s00, s01, s10, s11;
};

static Mat IDENT(void) {
    Mat m;
    m.w00 = 1.0; m.w01 = 0.0; m.w10 = 0.0; m.w11 = 1.0;
    m.s00 = 0.0; m.s01 = 0.0; m.s10 = 0.0; m.s11 = 0.0;
    return m;
}

static inline Mat mulMat(const Mat &A, const Mat &B) {
    Mat C;
    C.w00 = A.w00 * B.w00 + A.w01 * B.w10;
    C.w01 = A.w00 * B.w01 + A.w01 * B.w11;
    C.w10 = A.w10 * B.w00 + A.w11 * B.w10;
    C.w11 = A.w10 * B.w01 + A.w11 * B.w11;
    C.s00 = A.s00 * B.w00 + A.s01 * B.w10 + A.w00 * B.s00 + A.w01 * B.s10;
    C.s01 = A.s00 * B.w01 + A.s01 * B.w11 + A.w00 * B.s01 + A.w01 * B.s11;
    C.s10 = A.s10 * B.w00 + A.s11 * B.w10 + A.w10 * B.s00 + A.w11 * B.s10;
    C.s11 = A.s10 * B.w01 + A.s11 * B.w11 + A.w10 * B.s01 + A.w11 * B.s11;
    // 尺度归一化：答案只取 Num/Z 之比，故整体缩放安全；防止乘积下溢成 0。
    double mx = C.w00;
    if (C.w01 > mx) mx = C.w01;
    if (C.w10 > mx) mx = C.w10;
    if (C.w11 > mx) mx = C.w11;
    if (C.s00 > mx) mx = C.s00;
    if (C.s01 > mx) mx = C.s01;
    if (C.s10 > mx) mx = C.s10;
    if (C.s11 > mx) mx = C.s11;
    if (mx < 1e-120 && mx > 0.0) {
        const double k = 1e120;
        C.w00 *= k; C.w01 *= k; C.w10 *= k; C.w11 *= k;
        C.s00 *= k; C.s01 *= k; C.s10 *= k; C.s11 *= k;
    } else if (mx > 1e120) {
        const double k = 1e-120;
        C.w00 *= k; C.w01 *= k; C.w10 *= k; C.w11 *= k;
        C.s00 *= k; C.s01 *= k; C.s10 *= k; C.s11 *= k;
    }
    return C;
}

static int n, m;
static double p1v;
static double *pp = 0, *qq = 0;
// known[i]: -1 未知, 0 或 1 已知
static signed char *known = 0;

static int sz = 0;      // 迭代线段树叶子数（2 的幂）
static Mat *tr = 0;

static void setLeaf(int i, Mat &dst) {
    // 位置 i (2<=i<=n)
    double a = 1.0 - qq[i];  // x_{i-1}=0 -> x_i=0
    double b = qq[i];        // 0 -> 1
    double c = 1.0 - pp[i];  // 1 -> 0
    double d = pp[i];        // 1 -> 1
    signed char k = known[i];
    if (k == 0) { b = 0.0; d = 0.0; }
    else if (k == 1) { a = 0.0; c = 0.0; }
    dst.w00 = a; dst.w01 = b; dst.w10 = c; dst.w11 = d;
    dst.s00 = 0.0; dst.s01 = b; dst.s10 = 0.0; dst.s11 = d;
}

static void rebuild(int pos) { // pos 为内部下标 [0, sz)
    Mat leaf;
    setLeaf(pos + 2, leaf);
    int t = pos + sz;
    tr[t] = leaf;
    t >>= 1;
    while (t >= 1) {
        tr[t] = mulMat(tr[t << 1], tr[t << 1 | 1]);
        t >>= 1;
    }
}

int main(void) {
    // 读入整个 stdin
    size_t cap = 1 << 22, len = 0;
    inbuf = (char *)malloc(cap);
    for (;;) {
        if (len + (1 << 20) + 1 > cap) {
            cap <<= 1;
            inbuf = (char *)realloc(inbuf, cap);
        }
        size_t got = fread(inbuf + len, 1, (size_t)(1 << 20), stdin);
        len += got;
        if (got < (size_t)(1 << 20)) break;
    }
    inbuf[len] = '\0';
    inlen = len;
    inpos = 0;

    n = readInt();
    m = readInt();
    // type 字符串
    readWordFirst();

    pp = (double *)malloc(sizeof(double) * (size_t)(n + 2));
    qq = (double *)malloc(sizeof(double) * (size_t)(n + 2));
    known = (signed char *)malloc((size_t)(n + 3));

    p1v = readDbl();
    for (int i = 1; i <= n; i += 1) {
        if (i == 1) continue;
        pp[i] = readDbl();
        qq[i] = readDbl();
    }
    for (int i = 1; i <= n; i += 1) known[i] = -1;

    int leaves = (n >= 2) ? (n - 1) : 0;
    sz = 1;
    while (sz < leaves) sz <<= 1;
    tr = (Mat *)malloc(sizeof(Mat) * (size_t)(2 * sz + 2));
    {
        Mat idm = IDENT();
        for (int i = 1; i < 2 * sz; i += 1) tr[i] = idm;
    }
    for (int i = 0; i < leaves; i += 1) {
        Mat leaf;
        setLeaf(i + 2, leaf);
        tr[i + sz] = leaf;
    }
    for (int t = sz - 1; t >= 1; t -= 1) tr[t] = mulMat(tr[t << 1], tr[t << 1 | 1]);

    for (int op = 0; op < m; op += 1) {
        char ch = readWordFirst();
        int idx = readInt();
        if (ch == 'a' || ch == 'A') {
            int cv = readInt();
            known[idx] = (signed char)cv;
        } else {
            known[idx] = -1;
        }
        if (idx >= 2) rebuild(idx - 2);

        // 起点向量与 x_1 的贡献
        double v0 = 1.0 - p1v;
        double v1 = p1v;
        signed char k1 = known[1];
        if (k1 == 0) v1 = 0.0;
        else if (k1 == 1) v0 = 0.0;

        const Mat &R = tr[1]; // 覆盖 [2,n]
        // 左乘 v: a = v * W, b = v * S
        double a0 = v0 * R.w00 + v1 * R.w10;
        double a1 = v0 * R.w01 + v1 * R.w11;
        double b0 = v0 * R.s00 + v1 * R.s10;
        double b1 = v0 * R.s01 + v1 * R.s11;

        double Z = a0 + a1;
        // x_1 = 1 的贡献 = v1 * (W 第 1 行之和) + S 部分（x_2..x_n）
        double num1 = v1 * (R.w10 + R.w11);
        double Num = b0 + b1 + num1;

        double ans = (Z > 0.0) ? (Num / Z) : 0.0;
        printf("%.6f\n", ans);
    }
    return 0;
}
