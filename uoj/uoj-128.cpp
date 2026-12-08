// UOJ #128 【NOI2015】软件包管理器
// 树链剖分 (HLD) + 区间赋值线段树 (lazy)
// install x : 把根到 x 的路径全部置 1，答案 = 区间长度 - 原有 1 的个数
// uninstall x : 把 x 的子树全部置 0，答案 = 原有 1 的个数
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <algorithm>

namespace {

const int MAXN = 100005;

int n, q;
int par[MAXN];           // par[0] = -1
int head[MAXN], nxt[MAXN], to[MAXN], ecnt;
int sz[MAXN], heavy[MAXN], top[MAXN], dfn[MAXN];

int sumv[MAXN << 2];
int lazy_[MAXN << 2];    // -1 = 无标记, 0 / 1 = 赋值标记

// ---------- 输入 ----------
char *inbuf;
size_t inpos, insize;

void readInput(void) {
    FILE *f = stdin;
    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (len < 0) len = 0;
    insize = (size_t)len;
    inbuf = (char *)malloc(insize + 16);
    size_t got = 0;
    if (inbuf) {
        got = fread(inbuf, 1, insize, f);
        inbuf[got] = '\0';
    }
    inpos = 0;
    insize = got;
}

char outbuf[1 << 21];
size_t outpos = 0;

void writeInt(int v) {
    char tmp[16];
    int t = 0;
    if (v == 0) tmp[t++] = '0';
    while (v > 0) { tmp[t++] = (char)('0' + v % 10); v /= 10; }
    while (outpos + 2 < sizeof(outbuf) && t > 0) outbuf[outpos++] = tmp[--t];
    outbuf[outpos++] = '\n';
    if (outpos + 64 > sizeof(outbuf)) { fwrite(outbuf, 1, outpos, stdout); outpos = 0; }
}

void readInt(int &x) {
    while (inpos < insize) {
        char c = inbuf[inpos];
        if (c == '-' || (c >= '0' && c <= '9')) break;
        ++inpos;
    }
    int sign = 1;
    if (inpos < insize && inbuf[inpos] == '-') { sign = -1; ++inpos; }
    int r = 0;
    while (inpos < insize) {
        char c = inbuf[inpos];
        if (c < '0' || c > '9') break;
        r = r * 10 + (c - '0');
        ++inpos;
    }
    x = r * sign;
}

// ---------- 线段树 ----------
// 把 [ql,qr] 整体赋为 val，返回本次「状态真正改变」的位置个数
int assign(int node, int l, int r, int ql, int qr, int val) {
    if (ql <= l && r <= qr) {
        int ones = sumv[node];
        int changed = val ? (r - l + 1 - ones) : ones;
        sumv[node] = val ? (r - l + 1) : 0;
        lazy_[node] = val;
        return changed;
    }
    if (lazy_[node] != -1) {
        int lv = lazy_[node];
        int mid = (l + r) >> 1;
        lazy_[node << 1] = lv;
        sumv[node << 1] = lv ? (mid - l + 1) : 0;
        lazy_[node << 1 | 1] = lv;
        sumv[node << 1 | 1] = lv ? (r - mid) : 0;
        lazy_[node] = -1;
    }
    int mid = (l + r) >> 1;
    int res = 0;
    if (ql <= mid) res += assign(node << 1, l, mid, ql, qr, val);
    if (qr > mid) res += assign(node << 1 | 1, mid + 1, r, ql, qr, val);
    sumv[node] = sumv[node << 1] + sumv[node << 1 | 1];
    return res;
}

// ---------- 主过程 ----------
int stk[MAXN], order_[MAXN];

void solve(void) {
    readInt(n);
    par[0] = -1;
    ecnt = 0;
    memset(head, 0, sizeof(head));
    for (int i = 1; i < n; ++i) {
        int p;
        readInt(p);
        par[i] = p;
        ++ecnt;
        to[ecnt] = i;
        nxt[ecnt] = head[p];
        head[p] = ecnt;
    }

    // 迭代求子树大小与重儿子
    int sp = 0, cnt = 0;
    stk[sp++] = 0;
    while (sp > 0) {
        int u = stk[--sp];
        order_[cnt++] = u;
        for (int e = head[u]; e; e = nxt[e]) stk[sp++] = to[e];
    }
    for (int i = cnt - 1; i >= 0; --i) {
        int u = order_[i];
        sz[u] = 1;
        heavy[u] = -1;
        int best = 0;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            sz[u] += sz[v];
            if (sz[v] > best) { best = sz[v]; heavy[u] = v; }
        }
    }

    // 迭代分配 dfn：重链连续，且保持先序（子树区间连续）
    static int pendNode[MAXN], pendTop[MAXN];
    int psp = 0;
    pendNode[psp] = 0; pendTop[psp] = 0; ++psp;
    int cur = 0;
    while (psp > 0) {
        --psp;
        int u = pendNode[psp], tp = pendTop[psp];
        while (u != -1) {
            top[u] = tp;
            dfn[u] = ++cur;
            for (int e = head[u]; e; e = nxt[e]) {
                int v = to[e];
                if (v != heavy[u]) { pendNode[psp] = v; pendTop[psp] = v; ++psp; }
            }
            u = heavy[u];
        }
    }

    memset(lazy_, 0xFF, sizeof(lazy_));  // 全部初始化为 -1
    memset(sumv, 0, sizeof(sumv));

    readInt(q);
    for (int i = 0; i < q; ++i) {
        // 读操作名首字母：install -> 'i'，uninstall -> 'u'
        while (inpos < insize && !((inbuf[inpos] >= 'a' && inbuf[inpos] <= 'z'))) ++inpos;
        char op = (inpos < insize) ? inbuf[inpos] : 'i';
        while (inpos < insize && inbuf[inpos] >= 'a' && inbuf[inpos] <= 'z') ++inpos;
        int x;
        readInt(x);

        int ans;
        if (op == 'i') {
            ans = 0;
            int u = x;
            while (u != -1) {
                int t = top[u];
                ans += assign(1, 1, n, dfn[t], dfn[u], 1);
                u = par[t];
            }
        } else {
            ans = assign(1, 1, n, dfn[x], dfn[x] + sz[x] - 1, 0);
        }
        writeInt(ans);
        if (outpos > 0 && outpos + 64 > sizeof(outbuf)) {
            fwrite(outbuf, 1, outpos, stdout);
            outpos = 0;
        }
    }
    if (outpos > 0) { fwrite(outbuf, 1, outpos, stdout); outpos = 0; }
    free(inbuf);
}

}  // namespace

int main(void) {
    readInput();
    solve();
    return 0;
}
