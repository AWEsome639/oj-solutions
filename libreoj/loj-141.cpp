// LOJ-141 回文子串
// 初始串 |s| <= 1e5，Q <= 1e5 次操作：
//   1 t : 末尾接上 t
//   2 t : 前端接上 reverse(t)
//   3   : 询问当前 s 的非空回文子串个数（按位置/长度计不同，即计出现次数）
// 最终 |s| <= 4e5，|t| < 1000。
// 做法：双端回文自动机（eertree）。同时维护最长回文后缀 lastSuf 与最长回文前缀 lastPre。
//   - 末尾加字符：新增回文串恰为所有回文后缀，答案 += dep[lastSuf]（dep 为 link 链上的节点数）。
//   - 前端加字符：对称地，答案 += dep[lastPre]。
//   串存在一块大缓冲区里，用 base 指针支持两端增长，随机访问 O(1)。
#include <cstdio>
#include <cstring>
#include <cstdlib>
using namespace std;

static const int MAXN = 400005;      // 回文节点数上限（<= 串长 + 2）
static const int BUFSZ = 1200005;

struct Node {
    int len, link;
    int nxt[26];
    int dep;
};

static Node tn[MAXN];
static int tot;
static int lastSuf, lastPre;

static char buf[BUFSZ];
static int base, n;

static long long ans;

static inline char chAt(int i) { return buf[base + i]; }

static void initTree() {
    tot = 2;
    // 0 号：长度 -1 的虚拟根；1 号：长度 0 的空根
    tn[0].len = -1; tn[0].link = 0; tn[0].dep = 0;
    memset(tn[0].nxt, 0, sizeof(tn[0].nxt));
    tn[1].len = 0;  tn[1].link = 0; tn[1].dep = 0;
    memset(tn[1].nxt, 0, sizeof(tn[1].nxt));
    lastSuf = lastPre = 1;
}

static void backAdd(char c) {
    int ci = c - 'a';
    buf[base + n] = c;
    int p = lastSuf;
    while (true) {
        int L = tn[p].len;
        if (L == -1) break;
        int idx = n - L - 1;
        if (idx >= 0 && chAt(idx) == c) break;
        p = tn[p].link;
    }
    int nx = tn[p].nxt[ci];
    if (!nx) {
        int id = tot++;
        tn[id].len = tn[p].len + 2;
        tn[id].dep = 0;
        memset(tn[id].nxt, 0, sizeof(tn[id].nxt));
        if (tn[id].len == 1) {
            tn[id].link = 1;
        } else {
            int q = tn[p].link;
            while (true) {
                int L = tn[q].len;
                if (L == -1) break;
                int idx = n - L - 1;
                if (idx >= 0 && chAt(idx) == c) break;
                q = tn[q].link;
            }
            tn[id].link = tn[q].nxt[ci];
        }
        tn[id].dep = tn[tn[id].link].dep + 1;
        tn[p].nxt[ci] = id;
        nx = id;
    }
    lastSuf = nx;
    ans += tn[nx].dep;
    n++;
    if (tn[nx].len == n) lastPre = nx;      // 整个串成为回文
}

static void frontAdd(char c) {
    int ci = c - 'a';
    base--;
    buf[base] = c;
    n++;
    int p = lastPre;
    while (true) {
        int L = tn[p].len;
        if (L == -1) break;
        int idx = L + 1;                    // 新串里 X 之后那一格
        if (idx < n && chAt(idx) == c) break;
        p = tn[p].link;
    }
    int nx = tn[p].nxt[ci];
    if (!nx) {
        int id = tot++;
        tn[id].len = tn[p].len + 2;
        tn[id].dep = 0;
        memset(tn[id].nxt, 0, sizeof(tn[id].nxt));
        if (tn[id].len == 1) {
            tn[id].link = 1;
        } else {
            int q = tn[p].link;
            while (true) {
                int L = tn[q].len;
                if (L == -1) break;
                int idx = L + 1;
                if (idx < n && chAt(idx) == c) break;
                q = tn[q].link;
            }
            tn[id].link = tn[q].nxt[ci];
        }
        tn[id].dep = tn[tn[id].link].dep + 1;
        tn[p].nxt[ci] = id;
        nx = id;
    }
    lastPre = nx;
    ans += tn[nx].dep;
    if (tn[nx].len == n) lastSuf = nx;      // 整个串成为回文
}

static char tmp[1200005];

int main() {
    if (scanf("%s", tmp) != 1) return 0;
    int L0 = (int)strlen(tmp);
    base = 600000;
    n = 0;
    initTree();
    for (int i = 0; i < L0; i++) backAdd(tmp[i]);

    int Q;
    if (scanf("%d", &Q) != 1) return 0;
    for (int i = 0; i < Q; i++) {
        int op;
        if (scanf("%d", &op) != 1) break;
        if (op == 1) {
            if (scanf("%s", tmp) != 1) break;
            int len = (int)strlen(tmp);
            for (int j = 0; j < len; j++) backAdd(tmp[j]);
        } else if (op == 2) {
            if (scanf("%s", tmp) != 1) break;
            int len = (int)strlen(tmp);
            // 前端要接上 reverse(t)：等价于按 t 的顺序逐个往前面塞
            // 例：t = "ab" → 先塞 'a' 得 "a"+s，再塞 'b' 得 "ba"+s = reverse("ab")+s
            for (int j = 0; j < len; j++) frontAdd(tmp[j]);
        } else {
            printf("%lld\n", ans);
        }
    }
    return 0;
}
