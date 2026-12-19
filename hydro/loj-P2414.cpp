#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100005;

static int go[MAXN][26];
static int failLink[MAXN];
static int par[MAXN];

static int firstChild[MAXN];
static int nextSibling[MAXN];

static int tin[MAXN], tout[MAXN];
static int failHead[MAXN], failNext[MAXN];

static int qHead[MAXN], qNext[MAXN], qX[MAXN];
static int ansArr[MAXN];
static int posNode[MAXN];

static int bitTree[MAXN];
static int bitN;

static char inBuf[1 << 20];
static size_t inLen = 0, inPos = 0;

static inline char readChar() {
    if (inPos == inLen) {
        inLen = fread(inBuf, 1, sizeof(inBuf), stdin);
        inPos = 0;
        if (inLen == 0) return 0;
    }
    return inBuf[inPos++];
}

static inline int readInt() {
    char c = readChar();
    while (c && (c < '0' || c > '9')) c = readChar();
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = readChar();
    }
    return x;
}

static char outBuf[1 << 20];
static size_t outLen = 0;

static inline void writeInt(int x) {
    char tmp[16];
    int t = 0;
    if (x == 0) tmp[t++] = '0';
    while (x > 0) { tmp[t++] = (char)('0' + x % 10); x /= 10; }
    if (outLen + (size_t)t + 1 > sizeof(outBuf)) {
        fwrite(outBuf, 1, outLen, stdout);
        outLen = 0;
    }
    while (t > 0) outBuf[outLen++] = tmp[--t];
    outBuf[outLen++] = '\n';
}

static int stNode[2 * MAXN];
static unsigned char stState[2 * MAXN];

int main() {
    /* read the keystroke string */
    char c = readChar();
    while (c && (c == '\n' || c == '\r' || c == ' ' || c == '\t')) c = readChar();
    static char s[MAXN];
    int slen = 0;
    while (c && c != '\n' && c != '\r' && c != ' ' && c != '\t') {
        s[slen++] = c;
        c = readChar();
    }

    fill(firstChild, firstChild + MAXN, -1);
    fill(failHead, failHead + MAXN, -1);
    fill(qHead, qHead + MAXN, -1);

    int nodes = 0;
    int cur = 0;
    int nPrint = 0;

    for (int si = 0; si < slen; ++si) {
        char ch = s[si];
        if (ch >= 'a' && ch <= 'z') {
            int cc = ch - 'a';
            if (go[cur][cc] == 0) {
                go[cur][cc] = ++nodes;
                par[nodes] = cur;
                firstChild[nodes] = -1;
                nextSibling[nodes] = firstChild[cur];
                firstChild[cur] = nodes;
            }
            cur = go[cur][cc];
        } else if (ch == 'B') {
            cur = par[cur];
        } else {
            posNode[++nPrint] = cur;
        }
    }

    static int que[MAXN];
    int qh = 0, qt = 0;
    for (int cc = 0; cc < 26; ++cc) {
        int u = go[0][cc];
        if (u) {
            failLink[u] = 0;
            que[qt++] = u;
        }
    }
    while (qh < qt) {
        int v = que[qh++];
        int f = failLink[v];
        for (int cc = 0; cc < 26; ++cc) {
            int u = go[v][cc];
            if (u) {
                failLink[u] = go[f][cc];
                que[qt++] = u;
            } else {
                go[v][cc] = go[f][cc];
            }
        }
    }

    for (int v = 1; v <= nodes; ++v) {
        int f = failLink[v];
        failNext[v] = failHead[f];
        failHead[f] = v;
    }

    /* Euler tour of the fail tree (iterative) */
    int timer = 0;
    int top = 0;
    stNode[top] = 0; stState[top] = 0; ++top;
    while (top > 0) {
        --top;
        int u = stNode[top];
        unsigned char state = stState[top];
        if (state == 0) {
            tin[u] = ++timer;
            stNode[top] = u; stState[top] = 1; ++top;
            for (int v = failHead[u]; v != -1; v = failNext[v]) {
                stNode[top] = v; stState[top] = 0; ++top;
            }
        } else {
            tout[u] = timer;
        }
    }

    int m = readInt();
    for (int i = 1; i <= m; ++i) {
        int x = readInt();
        int y = readInt();
        int yNode = posNode[y];
        qX[i] = x;
        qNext[i] = qHead[yNode];
        qHead[yNode] = i;
    }

    bitN = timer;

    /* DFS over the trie; BIT marks nodes on the current root path */
    top = 0;
    stNode[top] = 0; stState[top] = 0; ++top;
    while (top > 0) {
        --top;
        int u = stNode[top];
        unsigned char state = stState[top];
        if (state == 0) {
            for (int idx = tin[u]; idx <= bitN; idx += idx & -idx) bitTree[idx]++;
            for (int qi = qHead[u]; qi != -1; qi = qNext[qi]) {
                int xNode = posNode[qX[qi]];
                int r = 0;
                for (int idx = tout[xNode]; idx > 0; idx -= idx & -idx) r += bitTree[idx];
                for (int idx = tin[xNode] - 1; idx > 0; idx -= idx & -idx) r -= bitTree[idx];
                ansArr[qi] = r;
            }
            stNode[top] = u; stState[top] = 1; ++top;
            for (int v = firstChild[u]; v != -1; v = nextSibling[v]) {
                stNode[top] = v; stState[top] = 0; ++top;
            }
        } else {
            for (int idx = tin[u]; idx <= bitN; idx += idx & -idx) bitTree[idx]--;
        }
    }

    for (int i = 1; i <= m; ++i) writeInt(ansArr[i]);
    if (outLen) fwrite(outBuf, 1, outLen, stdout);
    return 0;
}
