// UOJ 543 【统一省选2020】树
// 做法：设 a_c = v_c + dep[c]，则 val(x) = XOR_{c in sub(x)} (a_c - dep[x])。
// 自底向上合并（trie 合并，破坏性、每节点只销毁一次）；从孩子到父亲每个元素
// 的值恰好多 1，故每层对合并后的 trie 做一次整体加一。
// 01-trie（低位在根）整体加一 = 交换左右儿子 + 向新左儿子进进位。
// 根上维护 xr = 该 trie 内所有 (value>>level) 的异或，即 val(x)。
#include <cstdio>
#include <cstdlib>
#include <cstring>

static const int MAXN = 525200;
static const int MAXNODE = 11030000;

static int c0[MAXNODE], c1[MAXNODE], cnt[MAXNODE], xr[MAXNODE];
static int tot = 1;  // 0 号为空结点

static inline int newNode() { return tot++; }

// 合并 a、b，返回新根；b 侧结点被销毁（每个结点至多销毁一次）
static int mergeT(int a, int b, int d) {
    if (!a) return b;
    if (!b) return a;
    if (d == 20) {
        cnt[a] += cnt[b];
        xr[a] ^= xr[b];
        return a;
    }
    cnt[a] += cnt[b];
    xr[a] ^= xr[b];
    c0[a] = mergeT(c0[a], c0[b], d + 1);
    c1[a] = mergeT(c1[a], c1[b], d + 1);
    return a;
}

// 整个 trie 内所有值加一
// 第 d 层：bit d = 1 的元素翻转该位并向前进位，bit d = 0 的不动
static inline void add1(int rt) {
    int st[24];
    int d = 0, u = rt;
    while (u && d < 20) {
        st[d] = u;
        int t = c0[u];
        c0[u] = c1[u];
        c1[u] = t;
        u = c0[u];
        ++d;
    }
    if (u) xr[u] ^= (cnt[u] & 1);  // 第 20 层叶子：bit20 全体翻转
    for (int dd = d - 1; dd >= 0; --dd) {
        int nd = st[dd];
        xr[nd] = ((xr[c0[nd]] ^ xr[c1[nd]]) << 1) | (cnt[c1[nd]] & 1);
    }
}

static inline int insertT(int rt, int value) {
    if (!rt) rt = newNode();
    int u = rt;
    for (int d = 0; d < 20; ++d) {
        ++cnt[u];
        xr[u] ^= (value >> d);
        int b = (value >> d) & 1;
        if (b) {
            if (!c1[u]) c1[u] = newNode();
            u = c1[u];
        } else {
            if (!c0[u]) c0[u] = newNode();
            u = c0[u];
        }
    }
    ++cnt[u];
    xr[u] ^= ((value >> 20) & 1);
    return rt;
}

static char *inbuf;
static int inpos = 0, inlen = 0;

static inline int readInt() {
    while (inpos < inlen && (inbuf[inpos] < '0' || inbuf[inpos] > '9')) ++inpos;
    int x = 0;
    while (inpos < inlen && inbuf[inpos] >= '0' && inbuf[inpos] <= '9') {
        x = x * 10 + (inbuf[inpos] - '0');
        ++inpos;
    }
    return x;
}

static int fc[MAXN], ns[MAXN], dep[MAXN], v[MAXN], ord[MAXN], troot[MAXN];

int main() {
    size_t cap = (size_t)1 << 25;
    inbuf = (char *)malloc(cap);
    size_t got = 0, r;
    while (got < cap && (r = fread(inbuf + got, 1, cap - got, stdin)) > 0) got += r;
    inlen = (int)got;

    int n = readInt();
    for (int i = 1; i <= n; ++i) v[i] = readInt();
    memset(fc, 0, sizeof(int) * (n + 1));
    for (int i = 2; i <= n; ++i) {
        int p = readInt();
        ns[i] = fc[p];
        fc[p] = i;
    }
    // BFS 求深度与拓扑序
    int qh = 0, qt = 0;
    ord[qt++] = 1;
    dep[1] = 0;
    while (qh < qt) {
        int x = ord[qh++];
        for (int c = fc[x]; c; c = ns[c]) {
            dep[c] = dep[x] + 1;
            ord[qt++] = c;
        }
    }
    long long ans = 0;
    for (int idx = n - 1; idx >= 0; --idx) {
        int x = ord[idx];
        int rt = 0;
        for (int c = fc[x]; c; c = ns[c]) rt = mergeT(rt, troot[c], 0);
        if (rt) add1(rt);
        rt = insertT(rt, v[x]);
        troot[x] = rt;
        ans += xr[rt];
    }
    printf("%lld\n", ans);
    return 0;
}
