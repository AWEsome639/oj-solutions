// =============================================================================
// LOJ #519 「LibreOJ β Round #2」数学上来先打表
// -----------------------------------------------------------------------------
// 题意：n 个点带点权，初始无边。m 个操作：
//   1 x y : 连双向边 x-y；
//   2 x   : 回到"第 x 次操作执行完之后"的状态（x = 0 表示初始状态）；
//   3 x y : 问 x 所在连通块内点权第 y 小的值，若连通块点数 < y 输出 -1。
// n, m <= 1e5，点权在 int 范围内，时限 2333ms，内存 50MiB。
//
// 思路（三段）：版本树 + 可回滚并查集 + 按块大小分裂的连通块权值结构。
//
// ── 一、版本树（离线）───────────────────────────────────────────────────────
//   记节点 i（0 <= i <= m）为"第 i 次操作执行完之后的状态"，节点 0 = 初始状态。
//   操作 i 对状态的影响：
//     * 1 x y：状态 = 节点 i-1 的状态再加一条边  ⇒ par(i) = i-1
//     * 3 x y：不改状态                          ⇒ par(i) = i-1
//     * 2 x  ：状态直接变成节点 x 的状态          ⇒ par(i) = x
//   合法输入里 2 操作的 x 一定指向已发生的历史（x < i，题面另说明 x 可为 0），
//   所以恒有 par(i) < i ⇒ 0..m 构成一棵以 0 为根的树。
//   对版本树 DFS：进入节点 i 时执行操作 i（1 就加边，3 就查询），离开时撤销，
//   则任意时刻 DSU 的形态 == 当前版本的状态。每个版本树节点只会进出一次，
//   所以整趟 DFS 总共只做 O(#op1) 次加边、O(#op3) 次查询 —— 这正是"离线"。
//
// ── 二、可回滚并查集 ───────────────────────────────────────────────────────
//   不路径压缩 + 按大小合并 ⇒ 树高 <= log2(n) ≈ 17（加边代价 O(log n)），
//   且并查集的"合并树"本身就能枚举一个连通块的全部点：
//   每次 union 把较小根的根节点 ra 挂到 rb 的 children 链上，则 rb 的子树
//   恰好等于该连通块的全部点（每个点 = 一个节点，合并树有 sz 个节点）。
//   回滚 = 恢复 uf / sz / 孩子链指针（LIFO，用进入节点时的 log 长度作为水位）。
//   注意：因为按大小合并，"较小一侧"就是合并树里较浅的一侧，
//   下面"把小块逐点插进大块"的策略与合并方向一致。
//
// ── 三、连通块的 k 小值结构（本题真正的难点，也是 50MiB 的来源）───────────
//   给每个点一个互不相同的"秩"：把所有点按 (权值, 点号) 排序，名次即秩。
//   ⇒ 秩的顺序 == 权值的顺序，同权重点也有不同秩（这一点很关键，见下）。
//   于是"连通块内第 k 小权值" == "连通块内第 k 小的秩所对应的权值"。
//
//   设块大小阈值 B（下面取 256）。连通块分两类：
//     (a) sz <= B 的"小块"：不存任何结构。查询时沿 DSU 合并树枚举它的
//         全部点（O(sz) <= O(B)），做一次 nth_element 取第 k 小。
//     (b) sz >  B 的"大块"：在共享内存池里给它一块 n 位的 bitset（bit r 表示
//         秩 r 这个点在块内），外加"每 8 个机器字(=512 位)一组的 popcount"
//         辅助数组。查询先扫 G2 = ceil(n/512) 个组找到目标组，再在组内
//         8 个机器字里找第 k 个 1 —— O(n/512 + 8)，n = 1e5 时约 204 次操作，
//         而不是 O(n/64) = 1563 次。
//
//   为什么阈值 B 与内存：一个新 bitset 只会在"两块都 <= B 的小块合并、结果 > B"
//   时创建（创建时大小 <= 2B）；而且创建出来的块当场就是大块，此后只能以
//   "大块参与"的方式再合并，永远不会成为下一次创建的一半 ⇒ 各创建事件的元素
//   互不重叠 ⇒ 整趟 DFS 的创建次数 <= n/(B+1)（回滚时旧块要原样还回去，
//   不能释放，所以池容量按这个上界给）。每槽 8*ceil(n/64) + 4*ceil(n/512) 字节。
//      B = 256, n = 1e5  ⇒  槽数 ~ 390，每槽 12504 + 784 ≈ 13.3 KB
//                        ⇒  bitset 池 ≈ 5.2 MB（加上别的数组总共 ~17 MB）
//   若 B 取 1（全用 bitset）需 n 槽 = 1.3 GB，这就是必须分块的原因。
//   查询代价：小块 O(B)，大块 O(n/512 + 8)。令 B ≈ n/512 ≈ 195 时两侧相等，
//   取 2 的幂 B = 256 便于阅读；查询最坏 ~256 次比较或 204 次 popcount。
//
// ── 四、并块时的三种情形（回滚要能精确还原）────────────────────────────────
//   union 时先按大小把 ra（小）挂到 rb（大）下，再按 rb 的状态分三种：
//     mode 1：rb 原本没有 bitset，且合并后 sz[rb] > B（刚跨过阈值）
//             ⇒ 新分配一个槽，从合并树枚举 rb 的全部点建表。撤销：把槽归还池顶。
//     mode 2：rb 已有 bitset、ra 还小（sz[ra] <= B）
//             ⇒ 枚举 ra 的 sz[ra] 个点，逐点置位（同时 +1 组计数）。
//                撤销：先恢复结构（ra 重新成为根，其子树不变），再逐点清位。
//     mode 3：rb 与 ra 都有 bitset（都 > B）
//             ⇒ 按机器字 OR 把 ra 的表并进 rb（组计数按 OR 后的 popcount 重算）。
//                撤销：dst[wd] &= ~src[wd]（局面里各点的秩互不相同 ⇒ 两表 bit 不重叠，
//                      故 AND-NOT 精确还原），组计数按还原后的 popcount 重算。
//   一致性依据（mode 2/3 的撤销正确性）：秩是每点唯一的，一个 bit 只可能属于
//   一个点，两个连通块的 bitset 不会有公共置位 ⇒ "并入的 bit" 恰好等于
//   "较小块的点集"，撤销时清掉这些点就等于恢复原状，不会误清别的点。
//   （反例：若把相同权值压成同一个秩 —— 旧稿 loj-519.cpp 就是这么做的 ——
//     bit 会重叠，k 小值的计数也会变成"不同权值个数"，同一权值的点会被算成 1 个。）
//
// ── 五、复杂度 ────────────────────────────────────────────────────────────
//   加边：O(log n) 找根；并块额外 O(min(sz) )，由小到大合并的经典摊还，
//         整棵版本树上的总代价为 O(n log n + m) 量级。
//   查询：O(B) 或 O(n/512 + 8)。
//   建表：每次跨阈值 O(B)（合并树枚举），整棵树上摊还 O(n log n)。
//   空间：O(n + m + (n/B)*(n/8)) 字节 ≈ 17 MB。
// =============================================================================

#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100000 + 5;
static const int MAXM = 100000 + 5;

// ------------------------------- 快速 IO ------------------------------------
// 输入上界估算：n 个点权，每个最坏 "-2147483648 " 12 字节 → 1.2 MB；
// m 行操作，每个最坏 "1 100000 100000\n" 15 字节 → 1.5 MB；合计 < 3 MB。
// 取 8 MB 缓冲，远大于上界；下面会断言"确实一次读完"（读满则说明缓冲不够，不能静默截断）。
static char ibuf[1 << 23];
static char *ipos, *iend;
static inline long long readInt() {
    while (ipos < iend && (*ipos < '0' || *ipos > '9') && *ipos != '-') ++ipos;
    int sgn = 1;
    if (ipos < iend && *ipos == '-') { sgn = -1; ++ipos; }
    long long x = 0;
    while (ipos < iend && *ipos >= '0' && *ipos <= '9') { x = x * 10 + (*ipos - '0'); ++ipos; }
    return sgn * x;
}
static char obuf[1 << 21];
static char *opos = obuf;
static inline void oflush() { fwrite(obuf, 1, (size_t)(opos - obuf), stdout); opos = obuf; }
static inline void wInt(long long x) {
    if ((size_t)(obuf + sizeof(obuf) - opos) < 32) oflush();
    if (x < 0) { *opos++ = '-'; x = -x; }
    char t[24]; int k = 0;
    do { t[k++] = (char)('0' + (int)(x % 10)); x /= 10; } while (x);
    while (k > 0) *opos++ = t[--k];
    *opos++ = '\n';
}

// ------------------------------- 数据 ---------------------------------------
static int n, m;
static int wt[MAXN];         // 原权值
static int rk[MAXN];         // 秩：0..n-1，按 (权值, 点号) 排序，互不相同
static int valByRank[MAXN];  // 秩 -> 权值

static int parV[MAXM];            // 版本树父亲
static unsigned char kind[MAXM];  // 1 / 2 / 3
static int ax[MAXM], ay[MAXM];

static int cbeg[MAXM];        // 孩子 CSR 起点（长度 m+2）
static int children[MAXM];    // 孩子表（长度 m）

// 可回滚并查集 + 合并树
static int uf[MAXN], szc[MAXN], fch[MAXN], sib[MAXN], bigId[MAXN];
static int tstk[MAXN];        // 合并树枚举用的栈
static int scratch[MAXN];     // 小块查询时的取值缓冲（实际只用到 B+1 个）
static int ansArr[MAXM];
static int markLog[MAXM];     // 每个版本节点进入时的 log 水位

// 回滚日志
struct Rec { int ra, rb, slot; unsigned char mode; };
// mode: 1 = 本次新建了 bitset（slot 有效）；2 = 逐点插入；3 = 整表 OR
// 0 不出现（不产生日志项），因此日志长度 <= #op1 <= m
static Rec ulog[MAXM + 5];
static int ulogN;

// bitset 池
static int W;      // 每块 bitset 的机器字数 = ceil(n/64)
static int G2;     // 每块 bitset 的组数（8 字一组）= ceil(W/8)
static vector<unsigned long long> bsPool;
static vector<int> grpPool;
static int poolTop;

static int B;      // 大块阈值（sz > B 才建 bitset）

static inline int findRoot(int x) {
    while (uf[x] != x) x = uf[x];
    return x;
}

static inline int allocSlot() {
    int k = poolTop++;
    size_t need = (size_t)(k + 1) * (size_t)W;
    if (bsPool.size() < need) bsPool.resize(need * 2 + 64, 0ULL);
    size_t gneed = (size_t)(k + 1) * (size_t)G2;
    if (grpPool.size() < gneed) grpPool.resize(gneed * 2 + 64, 0);
    memset(&bsPool[(size_t)k * (size_t)W], 0, sizeof(unsigned long long) * (size_t)W);
    memset(&grpPool[(size_t)k * (size_t)G2], 0, sizeof(int) * (size_t)G2);
    return k;
}

// 把 root 的整棵合并树（= 该连通块的全部点）建成 bitset
static inline void buildBits(int root, int slot) {
    unsigned long long *b = &bsPool[(size_t)slot * (size_t)W];
    int *g = &grpPool[(size_t)slot * (size_t)G2];
    int top = 0;
    tstk[top++] = root;
    while (top > 0) {
        int u = tstk[--top];
        int r = rk[u];
        b[r >> 6] |= 1ULL << (r & 63);   // 秩 < n <= 1e5，(r&63) < 64，移位安全
        g[r >> 9] += 1;
        for (int c = fch[u]; c != 0; c = sib[c]) tstk[top++] = c;
    }
}

// 把 root 的整棵合并树的点逐个清位（撤销 mode 2）
static inline void clearBits(int root, int slot) {
    unsigned long long *b = &bsPool[(size_t)slot * (size_t)W];
    int *g = &grpPool[(size_t)slot * (size_t)G2];
    int top = 0;
    tstk[top++] = root;
    while (top > 0) {
        int u = tstk[--top];
        int r = rk[u];
        b[r >> 6] &= ~(1ULL << (r & 63));
        g[r >> 9] -= 1;
        for (int c = fch[u]; c != 0; c = sib[c]) tstk[top++] = c;
    }
}

// 把 src 槽的 bitset 并进 dst 槽（撤销 mode 3 为 orUndo）
static inline void orBits(int dst, int src) {
    unsigned long long *d = &bsPool[(size_t)dst * (size_t)W];
    const unsigned long long *s = &bsPool[(size_t)src * (size_t)W];
    int *g = &grpPool[(size_t)dst * (size_t)G2];
    for (int gi = 0; gi < G2; ++gi) {
        int w0 = gi * 8;
        int w1 = w0 + 8; if (w1 > W) w1 = W;
        int add = 0;
        for (int wd = w0; wd < w1; ++wd) {
            unsigned long long nw = d[wd] | s[wd];
            add += __builtin_popcountll(nw) - __builtin_popcountll(d[wd]);
            d[wd] = nw;
        }
        g[gi] += add;
    }
}
static inline void orBitsUndo(int dst, int src) {
    unsigned long long *d = &bsPool[(size_t)dst * (size_t)W];
    const unsigned long long *s = &bsPool[(size_t)src * (size_t)W];
    int *g = &grpPool[(size_t)dst * (size_t)G2];
    // 两表置位互不重叠（秩每点唯一）⇒ AND-NOT 精确还原
    for (int gi = 0; gi < G2; ++gi) {
        int w0 = gi * 8;
        int w1 = w0 + 8; if (w1 > W) w1 = W;
        int cnt = 0;
        for (int wd = w0; wd < w1; ++wd) {
            d[wd] &= ~s[wd];
            cnt += __builtin_popcountll(d[wd]);
        }
        g[gi] = cnt;
    }
}

// 大块上取第 k 小（k 已保证 1 <= k <= sz）
static inline int kthBig(int slot, int k) {
    const int *g = &grpPool[(size_t)slot * (size_t)G2];
    int gi = 0;
    while (gi < G2 && k > g[gi]) { k -= g[gi]; ++gi; }
    assert(gi < G2);                                   // 组计数自洽时必然找得到
    const unsigned long long *b = &bsPool[(size_t)slot * (size_t)W];
    int w0 = gi * 8;
    int w1 = w0 + 8; if (w1 > W) w1 = W;
    for (int wd = w0; wd < w1; ++wd) {
        unsigned long long x = b[wd];
        int c = __builtin_popcountll(x);
        if (k > c) { k -= c; continue; }
        while (k > 1) { x &= x - 1; --k; }             // 消掉前 k-1 个 1
        return wd * 64 + __builtin_ctzll(x);
    }
    assert(false);                                     // 不可达
    return -1;
}

int main() {
    size_t got = fread(ibuf, 1, sizeof(ibuf), stdin);
    assert(got < sizeof(ibuf));          // 见上：输入不会撑满缓冲，读满说明缓冲不够大而不是"读完了"
    ipos = ibuf; iend = ibuf + got;

    n = (int)readInt();
    m = (int)readInt();
    for (int i = 1; i <= n; ++i) wt[i] = (int)readInt();

    // ---- 秩：按 (权值, 点号) 排序，名次互不相同 ----
    {
        vector<int> ord(n);
        for (int i = 0; i < n; ++i) ord[i] = i + 1;
        sort(ord.begin(), ord.end(), [](int a, int b) {
            if (wt[a] != wt[b]) return wt[a] < wt[b];
            return a < b;
        });
        for (int i = 0; i < n; ++i) { rk[ord[i]] = i; valByRank[i] = wt[ord[i]]; }
    }

    // ---- 读操作 & 建版本树 ----
    for (int i = 1; i <= m; ++i) {
        int t = (int)readInt();
        kind[i] = (unsigned char)t;
        if (t == 1) {
            ax[i] = (int)readInt(); ay[i] = (int)readInt();
            parV[i] = i - 1;
        } else if (t == 2) {
            int x = (int)readInt();
            // 合法输入里 x 只能指向已发生的历史：0 <= x < i。
            // 这不是"裁剪"而是题面前提；若数据违反，断言立刻暴露，绝不静默改写。
            assert(0 <= x && x < i);
            parV[i] = x;
        } else {
            ax[i] = (int)readInt(); ay[i] = (int)readInt();
            parV[i] = i - 1;
        }
    }

    // ---- 版本树孩子表（CSR）----
    const int NV = m + 1;                 // 节点 0..m
    for (int i = 0; i <= NV; ++i) cbeg[i] = 0;
    for (int i = 1; i <= m; ++i) cbeg[parV[i]] += 1;
    {
        int sum = 0;
        for (int i = 0; i < NV; ++i) { int c = cbeg[i]; cbeg[i] = sum; sum += c; }
        cbeg[NV] = sum;
    }
    {
        static int pos[MAXM];
        for (int i = 0; i < NV; ++i) pos[i] = cbeg[i];
        for (int i = 1; i <= m; ++i) children[pos[parV[i]]++] = i;
    }

    // ---- bitset 池初始化 ----
    W = (n + 63) / 64;
    if (W < 1) W = 1;
    G2 = (W + 7) / 8;
    if (G2 < 1) G2 = 1;
    B = 256;
    {
        int slots = n / (B + 1) + 8;             // 见文件头：创建事件互不重叠 ⇒ 槽数 <= n/(B+1)
        bsPool.assign((size_t)slots * (size_t)W, 0ULL);
        grpPool.assign((size_t)slots * (size_t)G2, 0);
    }
    poolTop = 0;

    // ---- DSU 初始化 ----
    for (int i = 1; i <= n; ++i) { uf[i] = i; szc[i] = 1; fch[i] = 0; sib[i] = 0; bigId[i] = -1; }
    ulogN = 0;

    // ---- 版本树 DFS ----
    static int stV[MAXM], stC[MAXM];
    markLog[0] = 0;
    int sp = 0;
    stV[sp] = 0; stC[sp] = cbeg[0]; ++sp;
    while (sp > 0) {
        int v = stV[sp - 1];
        if (stC[sp - 1] < cbeg[v + 1]) {
            int u = children[stC[sp - 1]++];
            markLog[u] = ulogN;
            // ---------------- 进入节点 u：执行操作 u ----------------
            if (kind[u] == 1) {
                int ra = findRoot(ax[u]);
                int rb = findRoot(ay[u]);
                if (ra != rb) {
                    if (szc[ra] > szc[rb]) { int t = ra; ra = rb; rb = t; }
                    // 把 ra 挂到 rb 下（按大小合并 ⇒ 树高 <= 17，且枚举代价 O(min)）
                    uf[ra] = rb;
                    szc[rb] += szc[ra];
                    sib[ra] = fch[rb]; fch[rb] = ra;

                    unsigned char mode = 0;
                    int slot = -1;
                    if (bigId[rb] < 0) {
                        if (szc[rb] > B) {                 // mode 1：刚跨过阈值
                            slot = allocSlot();
                            buildBits(rb, slot);
                            bigId[rb] = slot;
                            mode = 1;
                        }
                    } else if (bigId[ra] < 0) {            // mode 2：小块逐点并进大块
                        mode = 2;
                    } else {                               // mode 3：两个大块，整表 OR
                        mode = 3;
                    }

                    if (mode == 2) {
                        int dst = bigId[rb];
                        unsigned long long *b = &bsPool[(size_t)dst * (size_t)W];
                        int *g = &grpPool[(size_t)dst * (size_t)G2];
                        int top = 0;
                        tstk[top++] = ra;
                        while (top > 0) {
                            int x = tstk[--top];
                            int r = rk[x];
                            b[r >> 6] |= 1ULL << (r & 63);
                            g[r >> 9] += 1;
                            for (int c = fch[x]; c != 0; c = sib[c]) tstk[top++] = c;
                        }
                    } else if (mode == 3) {
                        orBits(bigId[rb], bigId[ra]);
                    }

                    ulog[ulogN].ra = ra; ulog[ulogN].rb = rb;
                    ulog[ulogN].slot = slot; ulog[ulogN].mode = mode;
                    ++ulogN;
                    // 注意：mode 0（两个小块、没跨阈值）也记一条，撤销时只需还原结构
                }
            } else if (kind[u] == 3) {
                int x = ax[u], k = ay[u];
                int r = findRoot(x);
                if (k <= 0 || k > szc[r]) {
                    ansArr[u] = -1;                        // 题面：不足 y 个输出 -1
                } else if (bigId[r] >= 0) {
                    int rr = kthBig(bigId[r], k);
                    ansArr[u] = valByRank[rr];
                } else {
                    // 小块：枚举合并树的全部点（= 块内所有点的秩），nth_element 取第 k 小
                    int cnt = 0;
                    int top = 0;
                    tstk[top++] = r;
                    while (top > 0) {
                        int y = tstk[--top];
                        scratch[cnt++] = rk[y];
                        for (int c = fch[y]; c != 0; c = sib[c]) tstk[top++] = c;
                    }
                    assert(cnt == szc[r]);                 // 枚举数必须等于块大小
                    nth_element(scratch, scratch + (k - 1), scratch + cnt);
                    ansArr[u] = valByRank[scratch[k - 1]];
                }
            }
            // kind == 2：状态不变，什么都不做

            stV[sp] = u; stC[sp] = cbeg[u]; ++sp;
        } else {
            // ---------------- 离开节点 v：回滚到进入时的水位 ----------------
            while (ulogN > markLog[v]) {
                --ulogN;
                Rec rc = ulog[ulogN];
                if (rc.mode == 1) {
                    assert(poolTop - 1 == rc.slot);        // 分配/归还必须严格 LIFO
                    --poolTop;
                    bigId[rc.rb] = -1;
                }
                // 先恢复合并树结构，再按需清位（此时 ra 重新是根，其子树 == 原来的点集）
                uf[rc.ra] = rc.ra;
                szc[rc.rb] -= szc[rc.ra];
                fch[rc.rb] = sib[rc.ra];
                if (rc.mode == 2) {
                    clearBits(rc.ra, bigId[rc.rb]);
                } else if (rc.mode == 3) {
                    orBitsUndo(bigId[rc.rb], bigId[rc.ra]);
                }
            }
            --sp;
        }
    }

    assert(poolTop == 0);                // 全部版本边都已撤销 ⇒ bitset 池应归零（结构性自检）
    for (int i = 1; i <= m; ++i) if (kind[i] == 3) wInt(ansArr[i]);
    oflush();
    return 0;
}
