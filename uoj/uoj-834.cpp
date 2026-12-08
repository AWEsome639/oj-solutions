// UOJ #834 【NOIP2023】词典
// 传统题，标准输入输出。
//
// 关键结论：
//   对单词 i，任意排列下 lexicographically 最小 = 字符升序 lo[i]，
//   任意排列下最大 = 字符降序 hi[i]。
//   要让 w'_i 小于所有其它 w'_j，各单词的排列互相独立，故令
//     w'_i = lo[i]，w'_j = hi[j] (j != i) 是最优选择。
//   可行 <=> lo[i] < min_{j != i} hi[j]。
//   于是只需求出 hi 的最小值与次小值下标 p1, p2：
//     i != p1 时门限为 hi[p1]；i == p1 时门限为 hi[p2]。
// 复杂度 O(n*m)。

#include <cstdio>
#include <cstring>
#include <algorithm>

static const int MAXN = 3000;
static const int MAXM = 3000;

static char lo[MAXN][MAXM + 1];  // 升序排列（最小）
static char hi[MAXN][MAXM + 1];  // 降序排列（最大）
static char buf[MAXN * (MAXM + 2) + 64];
static char ans[MAXN + 1];
static int cnt[26];

int main() {
    size_t got = fread(buf, 1, sizeof(buf) - 1, stdin);
    buf[got] = '\0';

    size_t pos = 0;
    int n = 0, m = 0;

    while (pos < got && (buf[pos] == ' ' || buf[pos] == '\n' || buf[pos] == '\r')) ++pos;
    while (pos < got && buf[pos] >= '0' && buf[pos] <= '9') { n = n * 10 + (buf[pos] - '0'); ++pos; }
    while (pos < got && (buf[pos] == ' ' || buf[pos] == '\n' || buf[pos] == '\r')) ++pos;
    while (pos < got && buf[pos] >= '0' && buf[pos] <= '9') { m = m * 10 + (buf[pos] - '0'); ++pos; }
    while (pos < got && (buf[pos] == ' ' || buf[pos] == '\n' || buf[pos] == '\r')) ++pos;

    for (int i = 0; i < n; ++i) {
        for (int c = 0; c < 26; ++c) cnt[c] = 0;
        for (int j = 0; j < m; ++j) ++cnt[(unsigned char)buf[pos + (size_t)j] - 'a'];
        pos += (size_t)m;

        int w = 0;
        for (int c = 0; c < 26; ++c) {
            for (int k = 0; k < cnt[c]; ++k) lo[i][w++] = (char)('a' + c);
        }
        w = m - 1;
        for (int c = 0; c < 26; ++c) {
            for (int k = 0; k < cnt[c]; ++k) hi[i][w--] = (char)('a' + c);
        }
        while (pos < got && (buf[pos] == '\n' || buf[pos] == '\r')) ++pos;
    }

    // hi 的最小值下标 p1
    int p1 = 0;
    for (int i = 1; i < n; ++i) {
        if (memcmp(hi[i], hi[p1], (size_t)m) < 0) p1 = i;
    }

    int p2 = -1;
    if (n > 1) {
        for (int i = 0; i < n; ++i) {
            if (i == p1) continue;
            if (p2 < 0 || memcmp(hi[i], hi[p2], (size_t)m) < 0) p2 = i;
        }
    }

    for (int i = 0; i < n; ++i) {
        int thr = (i == p1) ? p2 : p1;
        if (thr < 0) {
            ans[i] = '1';  // n == 1：题设自然成立
        } else {
            ans[i] = (memcmp(lo[i], hi[thr], (size_t)m) < 0) ? '1' : '0';
        }
    }
    ans[n] = '\0';

    fputs(ans, stdout);
    fputc('\n', stdout);
    return 0;
}
