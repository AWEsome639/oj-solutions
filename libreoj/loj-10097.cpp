// LOJ #10097 「一本通 3.5 练习 5」和平委员会 (POI 2001 Peaceful Commission)
// 2-SAT：m 条"互相厌恶"即 ¬a ∨ ¬b，建边 a -> mate(b), b -> mate(a)。
// 按 1..2n 升序贪心：优先选小编号，DFS 传播；失败则回滚改选其同党另一人。
// 该贪心同时判可行性（两选皆失败 => NIE）并给出字典序最小解。O(n+m)~O(n(n+m)) 实际极快。
#include <cstdio>
#include <cstring>

static const int MAXV = 16005;   // 2n <= 16000
static const int MAXE = 40005;   // 2m <= 40000

static int head[MAXV], nxt[MAXE], to[MAXE], ecnt;
static int col[MAXV];            // 0 未定, 1 入选, 2 排除
static int stk[MAXV], sn;        // 赋值栈（用于回滚）

static void addEdge(int u, int v) {
    to[ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt++;
}

// u 必须入选；冲突返回 false（调用方回滚）
static bool dfs(int u) {
    if (col[u] == 1) return true;
    if (col[u] == 2) return false;
    col[u] = 1;
    stk[sn++] = u;
    int mu = u ^ 1;
    if (col[mu] == 1) return false;
    if (col[mu] == 0) {
        col[mu] = 2;
        stk[sn++] = mu;
    }
    for (int e = head[u]; e != -1; e = nxt[e]) {
        if (!dfs(to[e])) return false;
    }
    return true;
}

static char ibuf[1 << 21];
static int ilen = 0, ipos = 0;
static inline int readInt() {
    while (true) {
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) return 0; }
        char c = ibuf[ipos];
        if (c == '-' || (c >= '0' && c <= '9')) break;
        ++ipos;
    }
    int sign = 1;
    if (ibuf[ipos] == '-') { sign = -1; ++ipos; }
    int x = 0;
    while (true) {
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) break; }
        char c = ibuf[ipos];
        if (c < '0' || c > '9') break;
        x = x * 10 + (c - '0');
        ++ipos;
    }
    return sign * x;
}

static char obuf[1 << 20];
static int olen = 0;
static inline void writeInt(int x) {
    char t[12];
    int k = 0;
    if (x == 0) t[k++] = '0';
    while (x > 0) { t[k++] = (char)('0' + x % 10); x /= 10; }
    while (k > 0) obuf[olen++] = t[--k];
    if (olen > (1 << 20) - 32) { fwrite(obuf, 1, olen, stdout); olen = 0; }
}

int main() {
    int n = readInt(), m = readInt();
    if (n <= 0) return 0;
    int nv = 2 * n;
    memset(head, -1, sizeof(int) * (size_t)nv);
    memset(col, 0, sizeof(int) * (size_t)nv);
    ecnt = 0;
    sn = 0;
    for (int i = 0; i < m; ++i) {
        int a = readInt() - 1, b = readInt() - 1;
        addEdge(a, b ^ 1);
        addEdge(b, a ^ 1);
    }
    for (int i = 0; i < nv; ++i) {
        if (col[i] != 0) continue;
        int mark = sn;
        if (!dfs(i)) {
            while (sn > mark) col[stk[--sn]] = 0;
            if (!dfs(i ^ 1)) {
                fwrite("NIE\n", 1, 4, stdout);
                return 0;
            }
        }
    }
    for (int i = 0; i < nv; ++i) {
        if (col[i] == 1) { writeInt(i + 1); obuf[olen++] = '\n'; }
    }
    if (olen) fwrite(obuf, 1, olen, stdout);
    return 0;
}
