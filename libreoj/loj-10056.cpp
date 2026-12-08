// LibreOJ #10056 「一本通 2.3 练习 5」The XOR-longest Path
// 原题：POJ 3764
//
// 题意：n 个点的带权树（1 <= n <= 1e5，0 <= w < 2^31），求树上一条路径的最大异或和。
//
// 做法：设 d[u] = 根到 u 的路径异或和。树上两点间路径唯一，
//       pathxor(u,v) = d[u] ^ d[v]（lca 以上的公共部分被异或两次抵消）。
//       故答案 = max_{u,v} d[u] ^ d[v]，用 0-1 Trie（bit 30..0 共 31 层）贪心求解。
//
// 复杂度：O(31n) 时间 / O(31n) 空间（Trie 结点 <= 31n+1）。
// 输入按「多组数据，读到 EOF」处理（LOJ 本题为单组；EOF 循环对单组同样正确）。

#include <cstdio>
#include <cstring>

namespace {

const int MAXN = 100005;          // 点数上限 1e5
const int MAXE = 200010;          // 无向边数上限 2*(n-1)
const int MAXT = MAXN * 31 + 5;   // Trie 结点上限

int head[MAXN];
int nxt[MAXE];
int to[MAXE];
int wt[MAXE];
int ecnt;

unsigned int distXor[MAXN];       // d[u]：根(1) 到 u 的路径异或和
bool visited[MAXN];

int ch[2][MAXT];                  // 0-1 Trie，结点 1 为根
int tot;

int que[MAXN];

// ---------------- 快速读入 ----------------
char inBuf[1 << 20];
size_t inLen = 0, inPos = 0;

inline int getChar() {
    if (inPos == inLen) {
        inLen = fread(inBuf, 1, sizeof(inBuf), stdin);
        inPos = 0;
        if (inLen == 0) return -1;
    }
    return inBuf[inPos++];
}

inline bool readInt(int &out) {
    int c = getChar();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = getChar();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') {
        neg = true;
        c = getChar();
    }
    long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = getChar();
    }
    out = neg ? static_cast<int>(-x) : static_cast<int>(x);
    return true;
}

inline void addEdge(int u, int v, int w) {
    to[ecnt] = v;
    wt[ecnt] = w;
    nxt[ecnt] = head[u];
    head[u] = ecnt++;
}

inline void trieInsert(unsigned int x) {
    int p = 1;
    for (int b = 30; b >= 0; --b) {
        int c = static_cast<int>((x >> b) & 1u);
        if (ch[c][p] == 0) {
            ++tot;
            ch[0][tot] = 0;
            ch[1][tot] = 0;
            ch[c][p] = tot;
        }
        p = ch[c][p];
    }
}

// 返回 Trie 中与 x 异或值最大的那个数（即最大异或值）
inline unsigned int trieMaxXor(unsigned int x) {
    int p = 1;
    unsigned int res = 0u;
    for (int b = 30; b >= 0; --b) {
        int c = static_cast<int>((x >> b) & 1u);
        if (ch[c ^ 1][p] != 0) {
            res |= (1u << b);
            p = ch[c ^ 1][p];
        } else {
            p = ch[c][p];
        }
    }
    return res;
}

// 处理一组数据，返回答案（n>=1 时路径至少含一个点，异或和为 0）
unsigned int solveCase(int n) {
    ecnt = 0;
    memset(head, -1, (static_cast<size_t>(n) + 1) * sizeof(int));
    memset(visited, 0, (static_cast<size_t>(n) + 1) * sizeof(bool));

    for (int i = 0; i < n - 1; ++i) {
        int u, v, w;
        if (!readInt(u) || !readInt(v) || !readInt(w)) break;
        addEdge(u, v, w);
        addEdge(v, u, w);
    }

    // 从 1 号点出发 BFS（迭代，避免深链爆栈）
    int qh = 0, qt = 0;
    distXor[1] = 0u;
    visited[1] = true;
    que[qt++] = 1;
    while (qh < qt) {
        int u = que[qh++];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (visited[v]) continue;
            visited[v] = true;
            distXor[v] = distXor[u] ^ static_cast<unsigned int>(wt[e]);
            que[qt++] = v;
        }
    }

    // 建 Trie（先清空到只剩根结点）
    tot = 1;
    ch[0][1] = 0;
    ch[1][1] = 0;
    for (int i = 1; i <= n; ++i) trieInsert(distXor[i]);

    unsigned int best = 0u;
    for (int i = 1; i <= n; ++i) {
        unsigned int cur = trieMaxXor(distXor[i]);
        if (cur > best) best = cur;
    }
    return best;
}

}  // namespace

int main() {
    int n;
    while (readInt(n)) {
        if (n <= 0) continue;
        unsigned int ans = solveCase(n);
        printf("%u\n", ans);
    }
    return 0;
}
