// UOJ #831 【CSP-S 2023】消消乐
// 标准 IO（附件无 grader.cpp/.h），必须有 main。
// 做法：串 s 可消除 <=> 其“栈归约”为空的等价表述：
//   记 pr(r) = s[1..r] 用「与栈顶相同则弹栈，否则压栈」得到的归约串（无相邻相同字符）。
//   该归约是自由积 (Z/2)^{*26} 上的正规形，是幺半群同态，
//   故 s[l..r] 可消除 <=> pr(l-1) == pr(r)。
//   于是答案 = 相同归约串的前缀对 (p<r) 计数。
//   归约串用 trie 精确互异化（节点 = (父节点, 字符)），零哈希碰撞。
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>

static const long long MAXN = 2000006;

int main() {
    size_t cap = (size_t)MAXN + 128;
    char *buf = (char *)malloc(cap);
    if (!buf) return 1;
    size_t got = fread(buf, 1, cap - 1, stdin);
    buf[got] = '\0';

    size_t i = 0;
    while (i < got && (buf[i] < '0' || buf[i] > '9')) i++;
    long long n = 0;
    while (i < got && buf[i] >= '0' && buf[i] <= '9') { n = n * 10 + (buf[i] - '0'); i++; }
    while (i < got && (buf[i] < 'a' || buf[i] > 'z')) i++;
    const char *s = buf + i;
    long long avail = (long long)(got - i);
    if (n > avail) n = avail;

    int *par = (int *)calloc((size_t)n + 2, sizeof(int));
    int *cnt = (int *)calloc((size_t)n + 2, sizeof(int));
    int *ech = (int *)calloc((size_t)n + 2, sizeof(int));   /* 该节点对应的末尾字符 */
    size_t M = 1;
    while (M < 2 * ((size_t)n + 2)) M <<= 1;
    unsigned long long *keys = (unsigned long long *)calloc(M, sizeof(unsigned long long));
    int *vals = (int *)calloc(M, sizeof(int));
    if (!par || !cnt || !ech || !keys || !vals) return 1;
    size_t mask = M - 1;

    int nodes = 0, cur = 0;
    cnt[0] = 1;                       /* 空前缀 */
    long long ans = 0;
    for (long long r = 0; r < n; r++) {
        if (s[r] < 'a' || s[r] > 'z') continue;   /* 防 CRLF 等杂符 */
        unsigned long long c = (unsigned long long)((unsigned char)s[r] - 'a');
        if (cur != 0 && (unsigned)ech[cur] == (unsigned)c) {
            cur = par[cur];                       /* 与栈顶相同：弹栈 */
        } else {
            unsigned long long key = (((unsigned long long)(unsigned)cur << 5) | c) + 1ULL;
            size_t pos = (size_t)((key * 0x9E3779B97F4A7C15ULL) >> 20) & mask;
            while (keys[pos] && keys[pos] != key) pos = (pos + 1) & mask;
            int id;
            if (keys[pos] == key) {
                id = vals[pos];
            } else {
                id = ++nodes;
                par[id] = cur;
                ech[id] = (int)c;
                keys[pos] = key;
                vals[pos] = id;
            }
            cur = id;                             /* 压栈 */
        }
        ans += cnt[cur];
        cnt[cur]++;
    }
    printf("%lld\n", ans);
    return 0;
}
