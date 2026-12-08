// UOJ #572 【CSP-S 2020】函数调用
// 标准输入输出题（无 SPJ）：一行 n 个整数，模 998244353。
//
// 做法：函数调用关系是不含递归的 DAG。
//   1) 对每个函数 u 求 mul[u] = 执行一次 u 对全体元素贡献的总乘因子
//      T=1: 1,  T=2: V,  T=3: prod mul[callee]。
//      迭代 DFS 求后序，按后序计算（O(m + sum C)）。
//   2) 求每个函数实际被调用次数 cnt[u]（模意义下）。
//      调用序列从右往左扫，维护后缀乘因子 cur：cnt[f] += cur, cur *= mul[f]。
//      再按逆后序（即拓扑序）把 cnt 下推：对 T=3 的 u，在其调用列表内从右往左维护后缀积 suf，
//      cnt[g] += cnt[u] * suf，suf *= mul[g]。
//   3) 答案 a[p] * (整个序列的总乘因子) + sum_{T=1, P=p} cnt[·] * V。
//
// 复杂度 O(n + m + sum C + Q)，空间 O(n + m + sum C)。迭代 DFS 避免 1e5 深度爆栈。

#include <cstdio>
#include <vector>

static const int MOD = 998244353;

// ---------- 快速读入 ----------
static const int BUFSZ = 1 << 16;
static char ibuf[BUFSZ];
static int ilen = 0, ipos = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, BUFSZ, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int sign = 1;
    if (c == '-') { sign = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sign;
}

// ---------- 快速输出 ----------
static char obuf[1 << 16];
static int opos = 0;

static inline void flushOut() {
    if (opos) { fwrite(obuf, 1, opos, stdout); opos = 0; }
}
static inline void putChar(char c) {
    if (opos == (int)sizeof(obuf)) flushOut();
    obuf[opos++] = c;
}
static void writeInt(int v) {
    if (v < 0) { putChar('-'); v = -v; }
    char tmp[12];
    int k = 0;
    do { tmp[k++] = (char)('0' + v % 10); v /= 10; } while (v);
    while (k) putChar(tmp[--k]);
}

int main() {
    int n = readInt();
    std::vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) a[i] = readInt();

    int m = readInt();
    std::vector<int> typ(m + 1), val(m + 1), pos(m + 1);
    std::vector<std::vector<int> > callee(m + 1);

    for (int j = 1; j <= m; ++j) {
        int t = readInt();
        typ[j] = t;
        if (t == 1) {
            pos[j] = readInt();
            val[j] = readInt();
        } else if (t == 2) {
            val[j] = readInt();
        } else {
            int c = readInt();
            callee[j].resize(c);
            for (int k = 0; k < c; ++k) callee[j][k] = readInt();
        }
    }

    int Q = readInt();
    std::vector<int> seq(Q);
    for (int i = 0; i < Q; ++i) seq[i] = readInt();

    // ---------- 迭代 DFS 求后序（被调用者先于调用者） ----------
    std::vector<int> order;
    order.reserve(m);
    {
        std::vector<char> vis(m + 1, 0);
        std::vector<int> idx(m + 1, 0);
        std::vector<int> st;
        st.reserve(m);
        for (int i = 1; i <= m; ++i) {
            if (vis[i]) continue;
            vis[i] = 1;
            st.push_back(i);
            while (!st.empty()) {
                int u = st.back();
                if (idx[u] < (int)callee[u].size()) {
                    int v = callee[u][idx[u]++];
                    if (!vis[v]) { vis[v] = 1; st.push_back(v); }
                } else {
                    order.push_back(u);
                    st.pop_back();
                }
            }
        }
    }

    // ---------- mul[u]：执行一次 u 的总乘因子 ----------
    std::vector<int> mul(m + 1, 1);
    for (int oi = 0; oi < m; ++oi) {
        int u = order[oi];
        long long s;
        if (typ[u] == 2) {
            s = val[u] % MOD;
        } else if (typ[u] == 3) {
            s = 1;
            for (size_t k = 0; k < callee[u].size(); ++k)
                s = s * mul[callee[u][k]] % MOD;
        } else {
            s = 1;
        }
        mul[u] = (int)s;
    }

    // ---------- 调用序列：从右往左，cnt[f] += 后缀积 ----------
    std::vector<int> cnt(m + 1, 0);
    long long cur = 1;
    for (int i = Q - 1; i >= 0; --i) {
        int f = seq[i];
        int nv = (int)((cnt[f] + cur) % MOD);
        cnt[f] = nv;
        cur = cur * mul[f] % MOD;
    }
    const long long totalMul = cur;

    // ---------- 逆后序 = 拓扑序，把 cnt 下推给被调用者 ----------
    for (int oi = m - 1; oi >= 0; --oi) {
        int u = order[oi];
        if (typ[u] != 3) continue;
        long long suf = 1;
        const long long cu = cnt[u];
        for (int k = (int)callee[u].size() - 1; k >= 0; --k) {
            int v = callee[u][k];
            int addv = (int)(cu * suf % MOD);
            int nv = cnt[v] + addv;
            if (nv >= MOD) nv -= MOD;
            cnt[v] = nv;
            suf = suf * mul[v] % MOD;
        }
    }

    // ---------- 合并答案 ----------
    std::vector<int> add(n + 1, 0);
    for (int u = 1; u <= m; ++u) {
        if (typ[u] != 1) continue;
        int p = pos[u];
        int inc = (int)((long long)cnt[u] * (val[u] % MOD) % MOD);
        int nv = add[p] + inc;
        if (nv >= MOD) nv -= MOD;
        add[p] = nv;
    }

    for (int i = 1; i <= n; ++i) {
        long long r = ((long long)a[i] % MOD) * totalMul % MOD;
        r += add[i];
        if (r >= MOD) r -= MOD;
        if (i > 1) putChar(' ');
        writeInt((int)r);
    }
    putChar('\n');
    flushOut();
    return 0;
}
