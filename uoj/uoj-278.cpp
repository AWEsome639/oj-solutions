// UOJ #278 【UTR #2】题目排列顺序
// 给定 f_i = 以 a_i 结尾的最长严格递增子序列长度，构造 1..n 的排列 a。
// 构造：按 f 值从小到大分组，同一组内按下标从大到小依次分配当前最小可用值。
// 正确性：同组若 i<j 则必须 a_i>a_j（否则 f_j>=f_i+1），故组内倒序给值成立；
// 跨组值域块递增，任取 i，其 LIS 长度 = f_i（前一组值全部更小且前一组至少有一个可取）。
#include <cstdio>
#include <vector>

// 可移植读入：只用标准 fread，不依赖 glibc 的 getchar_unlocked 扩展
static const int INBUF = 1 << 16;
static char ibuf[INBUF];
static int ipos = 0, ilen = 0;

static inline int nextChar() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, INBUF, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline int readInt() {
    int c = nextChar();
    while (c != -1 && (c < '0' || c > '9')) c = nextChar();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = nextChar(); }
    return x;
}

static const int OUTBUF = 1 << 16;
static char obuf[OUTBUF];
static int olen = 0;

static inline void writeInt(int x) {
    if (olen + 16 > OUTBUF) { fwrite(obuf, 1, olen, stdout); olen = 0; }
    if (x == 0) { obuf[olen++] = '0'; return; }
    char t[12];
    int k = 0;
    if (x < 0) { obuf[olen++] = '-'; x = -x; }
    while (x) { t[k++] = char('0' + x % 10); x /= 10; }
    while (k) obuf[olen++] = t[--k];
}

int main() {
    int n = readInt();
    std::vector<int> f(n + 1);
    int maxf = 0;
    for (int i = 1; i <= n; ++i) {
        f[i] = readInt();
        if (f[i] > maxf) maxf = f[i];
    }
    // 桶：bucket[v] 存所有 f_i == v 的下标（按下标递增顺序压入）
    std::vector<std::vector<int> > bucket(maxf + 1);
    for (int i = 1; i <= n; ++i) bucket[f[i]].push_back(i);

    std::vector<int> a(n + 1, 0);
    int cur = 0;
    for (int v = 1; v <= maxf; ++v) {
        // 组内下标从大到小 => 分配的数值从小到大
        for (int k = (int)bucket[v].size() - 1; k >= 0; --k) {
            a[bucket[v][k]] = ++cur;
        }
    }

    for (int i = 1; i <= n; ++i) {
        writeInt(a[i]);
        if (i < n) {
            if (olen >= OUTBUF) { fwrite(obuf, 1, olen, stdout); olen = 0; }
            obuf[olen++] = ' ';
        }
    }
    obuf[olen++] = '\n';
    fwrite(obuf, 1, olen, stdout);
    return 0;
}
