// UOJ #806 【UR #25】见贤思齐
// 提交形态：附件只有 ex_dat1..ex_dat6 的 .in/.out 样例数据，无 .h/grader => 标准 IO，必须有 main
//
// ---- 模型 ----
// 每天“开始的时候”并行判定：若 a[p_i] >= a[i] 则当天结束时 a[i] += 1（同一天互不影响）。
// 令 A_i(x) = i 首次达到 x 的那一天结束的时刻，则
//     A_i(x) = max(A_i(x-1), A_{p_i}(x-1)) + 1,   A_i(x) = 0  (x <= a_i)
// 记 u_i(x) = A_i(x) - x，可证 u_i(x) = max(-a_i, u_{p_i}(x-1))（关键：u_p 在 t>a_p 上单调不降，
// 故 max_{t in [a_i, x-1]} u_p(t) = max(-a_i, u_p(x-1))）。沿指针链展开得
//     A_i(x) = x - min{ a[v_j] : 0 <= j < L(x) },  L(x) = min{ j >= 1 : a[v_j] + j >= x }
// 于是 f_i(d) = max{ x : A_i(x) <= d } = max( a_i, max_{1<=j<=d} min( a[v_j]+j , d + min_{j'<j} a[v_{j'}] ) )
// 其中 v_0 = i, v_j = p[v_{j-1}]。此式对功能图（树 + 环，含自环）一致成立，环上 j 继续累加即可。
//
// ---- 求值 ----
// 设 PMB(l) = max_{1<=j<=l} (a[v_j] + j)，Amin(l) = min_{0<=j<=l} a[v_j]。
// 项 = min(PMB(l), d + Amin(l-1))：前者单调不降、后者单调不增 => 单项序列单峰，
// 谓词 P(l) = [PMB(l) <= d + Amin(l-1)] 关于 l 单调（先真后假）。
// 倍增找出最大 l* (<= d) 使 P(l*) 成立，答案 = max( a_i, PMB(l*), d + Amin(l*) )。
// 倍增表：up[k][v]=p^{2^k}(v)，maxB[k][v]=2^k 步内 max(a+局部下标)，
//         minA[k][v]=2^k 步内 min a，minAex[k][v]=前 2^k-1 步内 min a（谓词要排除末元素）。
#include <cstdio>
#include <cstdlib>
#include <cstring>

static const int LG = 19;         // 2^18 = 262144 > max d = 2e5
static const int INF = 0x3f3f3f3f;
static const int NEG = -0x3f3f3f3f;

static const int BUF = 1 << 16;
static char ibuf[BUF];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = (int)fread(ibuf, 1, BUF, stdin); ipos = 0; if (ilen <= 0) return -1; }
    return ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sgn;
}

int main() {
    int n = readInt();
    int q = readInt();
    if (n <= 0) return 0;

    int *a = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    int *p = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    for (int i = 1; i <= n; i++) a[i] = readInt();
    for (int i = 1; i <= n; i++) {
        int v = readInt();
        if (v < 1) v = 1;
        if (v > n) v = n;
        p[i] = v;
    }

    const size_t SZ = (size_t)(n + 1);
    int *up = (int *)malloc(sizeof(int) * SZ * LG);
    int *maxB = (int *)malloc(sizeof(int) * SZ * LG);
    int *minA = (int *)malloc(sizeof(int) * SZ * LG);
    int *minAex = (int *)malloc(sizeof(int) * SZ * LG);
#define UP(k, v)     up[(size_t)(k) * SZ + (v)]
#define MAXB(k, v)   maxB[(size_t)(k) * SZ + (v)]
#define MINA(k, v)   minA[(size_t)(k) * SZ + (v)]
#define MINAEX(k, v) minAex[(size_t)(k) * SZ + (v)]

    for (int v = 1; v <= n; v++) {
        int nv = p[v];
        UP(0, v) = nv;
        MAXB(0, v) = (int)((long long)a[nv] + 1);   // a <= 1e9, +1 不溢出 int
        MINA(0, v) = a[nv];
        MINAEX(0, v) = INF;                        // 空集
    }
    for (int k = 1; k < LG; k++) {
        int half = 1 << (k - 1);
        for (int v = 1; v <= n; v++) {
            int mid = UP(k - 1, v);
            UP(k, v) = UP(k - 1, mid);
            int m1 = MAXB(k - 1, v), m2 = MAXB(k - 1, mid);
            int t = (int)((long long)m2 + half);
            MAXB(k, v) = m1 > t ? m1 : t;
            int n1 = MINA(k - 1, v), n2 = MINA(k - 1, mid);
            MINA(k, v) = n1 < n2 ? n1 : n2;
            int e2 = MINAEX(k - 1, mid);
            MINAEX(k, v) = n1 < e2 ? n1 : e2;
        }
    }

    size_t obcap = (size_t)q * 12 + 32;
    char *obuf = (char *)malloc(obcap);
    size_t olen = 0;

    for (int qi = 0; qi < q; qi++) {
        int g = readInt();
        int d = readInt();
        if (g < 1) g = 1;
        if (g > n) g = n;

        int pos = 0;                 // 已确认 P 成立的最远位置
        int accMaxB = NEG;           // PMB(pos)
        int accMinA = a[g];          // Amin(pos) = min_{j<=pos}
        int cur = g;
        for (int k = LG - 1; k >= 0; k--) {
            int step = 1 << k;
            if (pos + step > d) continue;
            int cmb = MAXB(k, cur);
            int t = (int)((long long)cmb + pos);
            int candMaxB = accMaxB > t ? accMaxB : t;
            int e = MINAEX(k, cur);
            int candMin = accMinA < e ? accMinA : e;     // min_{j < pos+step}
            int cap = (int)((long long)d + candMin);
            if (candMaxB <= cap) {
                accMaxB = candMaxB;
                int m = MINA(k, cur);
                accMinA = accMinA < m ? accMinA : m;
                cur = UP(k, cur);
                pos += step;
            }
        }
        long long ans = a[g];
        if (pos >= 1 && accMaxB > ans) ans = accMaxB;
        if (pos < d) {
            long long t2 = (long long)d + accMinA;
            if (t2 > ans) ans = t2;
        }

        char tmp[16];
        int t = 0;
        if (ans <= 0) tmp[t++] = '0';
        while (ans > 0) { tmp[t++] = (char)('0' + (int)(ans % 10)); ans /= 10; }
        while (t > 0) obuf[olen++] = tmp[--t];
        obuf[olen++] = '\n';
        if (olen + 32 > obcap) { fwrite(obuf, 1, olen, stdout); olen = 0; }
    }
    if (olen) fwrite(obuf, 1, olen, stdout);
    fflush(stdout);
    return 0;
}
