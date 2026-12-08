// LOJ #2294 「NOI2002」银河英雄传说
//
// 题意：初始 30000 艘战舰各占一列（第 i 号在第 i 列）。
//   M i j —— 把第 i 号舰所在的整列（头在前尾在后）接到第 j 号舰所在列的尾部；
//   C i j —— 询问第 i、j 号舰之间隔了多少艘舰；不在同一列输出 -1。
//
// 算法：带权并查集
//   par[x]       父结点
//   distToPar[x] 到父结点的距离（同一列中相邻两舰距离为 1）
//   colSize[r]   根 r 所在列的战舰总数
//   M i j：找到两根 ri、rj，par[ri] = rj，distToPar[ri] = colSize[rj]（ri 整列落到 j 列尾部），
//          再 colSize[rj] += colSize[ri]。
//   C i j：不同根输出 -1；同根时两舰之间舰数 = |dist[i] - dist[j]| - 1。
//   路径压缩时把沿途结点的 dist 累加为「到根的距离」，单次操作近似 O(α(N))。
//
// 复杂度：时间 O(T·α(N))，空间 O(N)，N = 30000。
//
// 输入规模：T <= 500000，1 <= i, j <= 30000。

#include <cstdio>
#include <cstring>

static const int MAXN = 30000 + 5;

static int par[MAXN];
static int distToPar[MAXN];   // 到父结点的距离
static int colSize[MAXN];     // 仅对根有意义：该列战舰总数

// ---------- 快速输入 ----------
static char inBuf[1 << 20];
static int inLen = 0;
static int inPos = 0;

static inline int readChar() {
    if (inPos == inLen) {
        inLen = (int)fread(inBuf, 1, sizeof(inBuf), stdin);
        inPos = 0;
        if (inLen <= 0) return -1;
    }
    return (unsigned char)inBuf[inPos++];
}

// 跳过非数字字符后读一个非负整数；EOF 返回 false
static inline bool readInt(int &out) {
    int c = readChar();
    while (c != -1 && (c < '0' || c > '9')) c = readChar();
    if (c == -1) return false;
    out = 0;
    while (c >= '0' && c <= '9') {
        out = out * 10 + (c - '0');
        c = readChar();
    }
    return true;
}

// 读操作符（'M' 或 'C'），EOF 返回 -1
static inline int readOp() {
    int c = readChar();
    while (c != -1 && c != 'M' && c != 'C') c = readChar();
    return c;
}

// ---------- 快速输出 ----------
static char outBuf[1 << 20];
static int outPos = 0;

static inline void writeChar(char c) {
    if (outPos == (int)sizeof(outBuf)) {
        fwrite(outBuf, 1, (size_t)outPos, stdout);
        outPos = 0;
    }
    outBuf[outPos++] = c;
}

static void writeInt(int v) {
    if (v < 0) {
        writeChar('-');
        v = -v;
    }
    char tmp[12];
    int n = 0;
    if (v == 0) tmp[n++] = '0';
    while (v > 0) {
        tmp[n++] = (char)('0' + v % 10);
        v /= 10;
    }
    while (n > 0) writeChar(tmp[--n]);
    writeChar('\n');
}

static void flushOut() {
    if (outPos > 0) {
        fwrite(outBuf, 1, (size_t)outPos, stdout);
        outPos = 0;
    }
}

// ---------- 带权并查集（迭代版 find，避免长链递归） ----------
static int findRoot(int x) {
    int root = x;
    int total = 0;
    while (par[root] != root) {
        total += distToPar[root];
        root = par[root];
    }
    // 第二遍：把路径上每个结点直接挂到根，并写入它到根的距离
    int cur = x;
    int remain = total;
    while (par[cur] != cur) {
        int p = par[cur];
        int w = distToPar[cur];
        par[cur] = root;
        distToPar[cur] = remain;
        remain -= w;
        cur = p;
    }
    return root;
}

int main() {
    memset(distToPar, 0, sizeof(distToPar));
    for (int i = 0; i < MAXN; ++i) {
        par[i] = i;
        colSize[i] = 1;
    }

    int T = 0;
    if (!readInt(T)) return 0;

    for (int t = 0; t < T; ++t) {
        int op = readOp();
        if (op == -1) break;

        int a = 0, b = 0;
        if (!readInt(a)) break;
        if (!readInt(b)) break;

        int ra = findRoot(a);
        int rb = findRoot(b);

        if (op == 'M') {
            if (ra == rb) continue;            // 题面保证不会出现，防御性跳过
            par[ra] = rb;
            distToPar[ra] = colSize[rb];       // i 列整列落到 j 列尾部
            colSize[rb] += colSize[ra];
        } else {                               // 'C'
            if (ra != rb) {
                writeInt(-1);
            } else {
                int d = distToPar[a] - distToPar[b];
                if (d < 0) d = -d;
                writeInt(d - 1);
            }
        }
    }

    flushOut();
    return 0;
}
