// LOJ #10091 「一本通 3.5 例 1」受欢迎的牛  (USACO 2003 Fall)
// Tarjan 求强连通分量 + 缩点；缩点后出度为 0 的 SCC 恰有一个时，答案为该 SCC 点数，否则 0。
// C++14
#include <cstdio>
#include <cstring>

namespace {

const int MAXN = 10005;
const int MAXM = 50005;

int head[MAXN];     // 邻接表头，哨兵 -1（memset 置 0xFF）
int nxt[MAXM];      // 下一条边
int to[MAXM];       // 边终点
int ecnt = 0;

void addEdge(int u, int v) {
    ++ecnt;
    to[ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt;
}

int dfn[MAXN];      // 时间戳
int low[MAXN];      // 追溯值
int edgeIter[MAXN]; // 迭代 DFS 中每个点当前扫描到的边
int dfsStack[MAXN]; // 迭代 DFS 的显式调用栈
int dfsTop = 0;
int stk[MAXN];      // Tarjan 栈
int stkTop = 0;
bool inStk[MAXN];
int sccId[MAXN];    // 所属强连通分量编号
int sccSize[MAXN];  // 各强连通分量点数
int sccCnt = 0;
int timer = 0;

// 迭代版 Tarjan：从 start 出发求强连通分量，避免 1e4 深递归爆栈
void tarjan(int start) {
    dfn[start] = low[start] = ++timer;
    edgeIter[start] = head[start];
    dfsStack[dfsTop++] = start;
    stk[stkTop++] = start;
    inStk[start] = true;

    while (dfsTop > 0) {
        int u = dfsStack[dfsTop - 1];
        int e = edgeIter[u];
        if (e != -1) {
            edgeIter[u] = nxt[e];
            int v = to[e];
            if (dfn[v] == 0) {
                dfn[v] = low[v] = ++timer;
                edgeIter[v] = head[v];
                dfsStack[dfsTop++] = v;
                stk[stkTop++] = v;
                inStk[v] = true;
            } else if (inStk[v] && dfn[v] < low[u]) {
                low[u] = dfn[v];
            }
        } else {
            if (low[u] == dfn[u]) { // u 为一个强连通分量的根
                ++sccCnt;
                int cnt = 0;
                int w;
                do {
                    w = stk[--stkTop];
                    inStk[w] = false;
                    sccId[w] = sccCnt;
                    ++cnt;
                } while (w != u);
                sccSize[sccCnt] = cnt;
            }
            --dfsTop;
            if (dfsTop > 0) {
                int p = dfsStack[dfsTop - 1];
                if (low[u] < low[p]) low[p] = low[u];
            }
        }
    }
}

// 快速读入
const int BUFSZ = 1 << 16;
char buf[BUFSZ];
int bufLen = 0, bufPos = 0;

inline int readChar() {
    if (bufPos == bufLen) {
        bufLen = (int)fread(buf, 1, BUFSZ, stdin);
        bufPos = 0;
        if (bufLen <= 0) return -1;
    }
    return (unsigned char)buf[bufPos++];
}

inline int readInt() {
    int c = readChar();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = readChar();
    bool neg = false;
    if (c == '-') { neg = true; c = readChar(); }
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = readChar();
    }
    return neg ? -x : x;
}

int outDeg[MAXN];   // 缩点后各 SCC 的出边条数（只关心是否为 0）

} // namespace

int main() {
    memset(head, 0xFF, sizeof(head)); // 哨兵：-1
    memset(dfn, 0, sizeof(dfn));
    memset(inStk, 0, sizeof(inStk));
    memset(outDeg, 0, sizeof(outDeg));

    int n = readInt();
    int m = readInt();
    if (n <= 0) {
        printf("0\n");
        return 0;
    }
    for (int i = 0; i < m; ++i) {
        int a = readInt();
        int b = readInt();
        if (a >= 1 && a <= n && b >= 1 && b <= n) addEdge(a, b);
    }

    for (int i = 1; i <= n; ++i)
        if (dfn[i] == 0) tarjan(i);

    // 统计缩点图出度
    for (int u = 1; u <= n; ++u) {
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (sccId[u] != sccId[v]) ++outDeg[sccId[u]];
        }
    }

    int zeroCnt = 0, ans = 0;
    for (int c = 1; c <= sccCnt; ++c) {
        if (outDeg[c] == 0) {
            ++zeroCnt;
            ans = sccSize[c];
        }
    }
    if (zeroCnt != 1) ans = 0;

    printf("%d\n", ans);
    return 0;
}
