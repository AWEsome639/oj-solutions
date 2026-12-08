// UOJ #786 【CTS2023】琪露诺的符卡交换
// 构造：n 轮二分图完美匹配，把「人 i 的第 j 张牌」指派到列 colAssign[i][j]，
// 使每列都是 1..n 的排列；再做转置（对合）⇒ 每张牌恰好动一次。
// 输出 σ = P^{-1} T P 的对换：对 i<c，(i, invPos[i][c]) <-> (c, invPos[c][i])。
// 复杂度 O(n^3.5)（Hopcroft-Karp 每轮 O(n^2 sqrt n)），Σn<=200。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <queue>
#include <vector>
using namespace std;

static const int MAXN = 205;
static int n;
static int A[MAXN][MAXN];
static int remv[MAXN][MAXN];    // remv[i][t] = 第 i 行还剩几张种类 t
static int colAssign[MAXN][MAXN]; // colAssign[i][j] = 位置 j 的牌被指派到的列
static int invPos[MAXN][MAXN];    // invPos[k][i] = 第 i 行被指派到列 k 的位置
static int matchL[MAXN], matchR[MAXN], lvl[MAXN];
static vector<int> adj[MAXN];
static vector<int> posOf[MAXN][MAXN]; // posOf[i][t] = 第 i 行中值为 t 的位置

/* ---------- 快速输入 ---------- */
static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
static inline bool readInt(int &x) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    x = neg ? -(int)v : (int)v;
    return true;
}

/* ---------- 快速输出 ---------- */
static char obuf[1 << 23];
static int olen = 0;
static inline void flushOut() {
    if (olen) { fwrite(obuf, 1, olen, stdout); olen = 0; }
}
static inline void putInt(long long x) {
    if (olen > (1 << 23) - 32) flushOut();
    if (x < 0) { obuf[olen++] = '-'; x = -x; }
    char tmp[24];
    int l = 0;
    if (x == 0) tmp[l++] = '0';
    while (x) { tmp[l++] = (char)('0' + (int)(x % 10)); x /= 10; }
    while (l) obuf[olen++] = tmp[--l];
}
static inline void putCh(char c) {
    if (olen > (1 << 23) - 32) flushOut();
    obuf[olen++] = c;
}

/* ---------- Hopcroft-Karp ---------- */
static bool bfsLevel() {
    queue<int> q;
    bool found = false;
    for (int i = 0; i < n; i++) {
        if (matchL[i] == -1) { lvl[i] = 0; q.push(i); }
        else lvl[i] = -1;
    }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (size_t k = 0; k < adj[u].size(); k++) {
            int v = adj[u][k];
            int w = matchR[v];
            if (w == -1) found = true;
            else if (lvl[w] == -1) { lvl[w] = lvl[u] + 1; q.push(w); }
        }
    }
    return found;
}
static bool dfsAug(int u) {
    for (size_t k = 0; k < adj[u].size(); k++) {
        int v = adj[u][k];
        int w = matchR[v];
        if (w == -1 || (lvl[w] == lvl[u] + 1 && dfsAug(w))) {
            matchL[u] = v; matchR[v] = u;
            return true;
        }
    }
    lvl[u] = -1;
    return false;
}
// 求「人 -> 种类」完美匹配；成功返回 true
static bool perfectMatching() {
    for (int i = 0; i < n; i++) { matchL[i] = -1; adj[i].clear(); }
    for (int v = 0; v < n; v++) matchR[v] = -1;
    for (int i = 0; i < n; i++)
        for (int t = 0; t < n; t++)
            if (remv[i][t] > 0) adj[i].push_back(t);
    for (size_t i = 0; i < (size_t)n; i++)
        if (adj[i].empty()) return false;
    while (bfsLevel()) {
        for (int i = 0; i < n; i++)
            if (matchL[i] == -1) dfsAug(i);
    }
    for (int i = 0; i < n; i++)
        if (matchL[i] == -1) return false;
    return true;
}

int main() {
    int T;
    if (!readInt(T)) return 0;
    if (T < 0) { fputs("bad T\n", stderr); abort(); }
    for (int tc = 0; tc < T; tc++) {
        if (!readInt(n)) { fputs("truncated input\n", stderr); abort(); }
        if (n < 1 || n > 200) { fputs("n out of range\n", stderr); abort(); }
        bool ok = true;
        for (int i = 0; i < n; i++) {
            for (int t = 0; t < n; t++) { remv[i][t] = 0; posOf[i][t].clear(); }
        }
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                int v;
                if (!readInt(v)) { fputs("truncated matrix\n", stderr); abort(); }
                if (v < 1 || v > n) { ok = false; v = 1; } // 畸形输入：标记无解
                A[i][j] = v;
                remv[i][v - 1]++;
                posOf[i][v - 1].push_back(j);
            }
        }
        // 必要条件：每种牌总数恰为 n
        for (int t = 0; t < n && ok; t++) {
            int s = 0;
            for (int i = 0; i < n; i++) s += remv[i][t];
            if (s != n) ok = false;
        }
        // n 轮匹配：第 k 轮决定每人的哪张牌进第 k 列
        for (int k = 0; k < n && ok; k++) {
            if (!perfectMatching()) { ok = false; break; }
            for (int i = 0; i < n; i++) {
                int t = matchL[i];
                if (posOf[i][t].empty()) { ok = false; break; } // 理论不可能
                int j = posOf[i][t].back();
                posOf[i][t].pop_back();
                colAssign[i][j] = k;
                invPos[k][i] = j;
                remv[i][t]--;
            }
        }
        if (!ok) {
            putInt(-1); putCh('\n');
            continue;
        }
        // 自检：σ 必须是对合（实现错误时立刻崩，不静默出错解）
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) {
                int c = colAssign[i][j];
                int j2 = invPos[i][c];
                if (colAssign[c][j2] != i || invPos[c][i] != j) {
                    fputs("involution check failed\n", stderr);
                    abort();
                }
            }
        long long m = (long long)n * (n - 1) / 2;
        putInt(m); putCh('\n');
        for (int i = 0; i < n; i++)
            for (int c = i + 1; c < n; c++) {
                // 格 (i, j=invPos[c][i]) <-> 格 (c, invPos[i][c])
                putInt(i + 1); putCh(' ');
                putInt(invPos[c][i] + 1); putCh(' ');
                putInt(c + 1); putCh(' ');
                putInt(invPos[i][c] + 1); putCh('\n');
            }
    }
    flushOut();
    return 0;
}
