// UOJ #158 【清华集训2015】静态仙人掌
// 仙人掌(所有简单环长度为奇数, 保证最短/最长简单路径唯一), 点有黑白两色(初始全黑)
//  op=1: 翻转 x 到根的最短路径上所有点
//  op=2: 翻转 x 到根的最长简单路径上所有点
//  op=3: 询问 x 的子仙人掌中黑点数
//
// 上一版是「逐点上爬 + 树状数组」, 三角形串上每次操作要走 O(n) 个点(实测 14.4 s)。
// 这一版把「要走哪些点」全部预处理成点集, 每次操作只做一次 O(n/64) 的 bitset 异或。
//
//  1) 从根 BFS 建树。每条 BFS 树边恰好把距离减 1, 所以 BFS 树上的根路径就是最短路;
//     题面保证最短路唯一, 因此 op=1 要翻转的点集 = x 在 BFS 树上的祖先链, 且每个 x 一条。
//  2) 环长为奇数 L = 2h+1。环顶 z 到环上各点的 BFS 距离 = min(i, L-i), 于是深度为 h 的
//     两点 a_h,b_h 相邻 —— 那就是该环唯一的非树边, 环被它分成两条长度 h 的链
//     A = z,a_1..a_h 与 B = z,b_1..b_h, 且 fa[a_i]=a_{i-1}, fa[b_j]=b_{j-1}。
//     对 a_i (1<=i<=h): 沿 A 到 z 走 i 步, 绕 B 走 2h+1-i 步, 恒有 2h+1-i > i,
//     故最长路必绕远: a_i -> a_h -> b_h -> b_1 -> z -> 再走 z 的最长路。于是
//        LP(a_h) = {a_h} ∪ ({b_1..b_h} ∪ LP(z)),   LP(a_i) = LP(a_{i+1}) ∪ {a_i}
//        LP(b_h) = {b_h} ∪ ({a_1..a_h} ∪ LP(z)),   LP(b_j) = LP(b_{j+1}) ∪ {b_j}
//     桥边点(不在任何环上): LP(x) = LP(fa[x]) ∪ {x}。全部按 BFS 序递推, 每次 O(1) 次拷贝。
//  3) 子仙人掌: DFS 序里把「环的继续子」son[x] 放到最后访问, 则
//        子仙人掌(x) = 圆点集合在 DFS 序上的区间 [dfn[x], mxd[x]]
//     (mxd 在进入 son 子树之前记下; x 在环上时整个环的边都会被删, 环往下的那半截
//      正是 son[x] 的子树, 必须排除; x 是环顶/桥边点时 son 为空, 区间就是整棵子树。)
//  4) 点集做成 bitset, 按 2048 bit 一行「可持久化共享」: LP(a_i) 只比 LP(a_{i+1}) 多一个 bit,
//     拷贝时只复制被改动的行块, 于是 n 个点集只要 O(n·n/2048) 的内存。
//     状态 bitset 里 bit=1 表示黑; op=1/2 直接异或对应点集, op=3 就是区间 popcount。
//
// 复杂度: 预处理 O(n + n·n/2048) 时间与空间; 每次操作 O(n/64)。
#include <cstdio>
#include <cstring>
#include <cstdlib>

typedef unsigned long long u64;

namespace {

const int ROW_WORDS = 32;   // 一行 32 个 u64 = 2048 bit

char *gBuf = 0;
size_t gPos = 0, gLen = 0;

void readAll() {
    size_t cap = 1u << 20;
    gBuf = (char *)malloc(cap);
    for (;;) {
        size_t got = fread(gBuf + gLen, 1, cap - gLen, stdin);
        gLen += got;
        if (got == 0) break;
        if (gLen == cap) {
            cap <<= 1;
            char *bigger = (char *)malloc(cap);
            memcpy(bigger, gBuf, gLen);
            free(gBuf);
            gBuf = bigger;
        }
    }
    gPos = 0;
}

int readInt() {
    while (gPos < gLen && (gBuf[gPos] < '0' || gBuf[gPos] > '9')) ++gPos;
    int x = 0;
    while (gPos < gLen && gBuf[gPos] >= '0' && gBuf[gPos] <= '9') {
        x = x * 10 + (gBuf[gPos] - '0');
        ++gPos;
    }
    return x;
}

}  // namespace

int main() {
    readAll();
    int n = readInt(), m = readInt(), q = readInt();
    if (n <= 0) return 0;

    // ---------- 读图 (邻接表) ----------
    int ecnt = m > 0 ? m : 1;
    int *head = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    for (int i = 0; i <= n; i++) head[i] = -1;
    int *enxt = (int *)malloc(sizeof(int) * (size_t)(2 * ecnt));
    int *eto = (int *)malloc(sizeof(int) * (size_t)(2 * ecnt));
    int *eu = (int *)malloc(sizeof(int) * (size_t)ecnt);
    int *ev = (int *)malloc(sizeof(int) * (size_t)ecnt);
    for (int i = 0; i < m; i++) {
        int u = readInt(), v = readInt();
        eu[i] = u;
        ev[i] = v;
        eto[2 * i] = v;
        enxt[2 * i] = head[u];
        head[u] = 2 * i;
        eto[2 * i + 1] = u;
        enxt[2 * i + 1] = head[v];
        head[v] = 2 * i + 1;
    }

    // ---------- 1) BFS 树: fa / dep / BFS 序 ----------
    int *fa = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    int *dep = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    int *ord = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    int *que = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    for (int i = 0; i <= n; i++) { fa[i] = 0; dep[i] = -1; }
    int qh = 0, qt = 0, oc = 0;
    dep[1] = 0;
    que[qt++] = 1;
    ord[oc++] = 1;
    while (qh < qt) {
        int u = que[qh++];
        for (int e = head[u]; e != -1; e = enxt[e]) {
            int v = eto[e];
            if (dep[v] < 0) {
                dep[v] = dep[u] + 1;
                fa[v] = u;
                que[qt++] = v;
                ord[oc++] = v;
            }
        }
    }

    // ---------- 2) 找环: 每条非树边(两端同深度)对应一个环, 拆成两条等长链 ----------
    int *son = (int *)calloc((size_t)(n + 1), sizeof(int));            // 环上继续往下的子
    unsigned char *isCh = (unsigned char *)calloc((size_t)(n + 1), 1);  // 是否是环上非顶点
    int *chainBuf = (int *)malloc(sizeof(int) * (size_t)(2 * n + 2));
    int *cycTop = (int *)malloc(sizeof(int) * (size_t)(ecnt + 1));
    int *cycOff = (int *)malloc(sizeof(int) * (size_t)(ecnt + 1));
    int *cycH = (int *)malloc(sizeof(int) * (size_t)(ecnt + 1));
    int chainCnt = 0, nc = 0;
    for (int i = 0; i < m; i++) {
        int u = eu[i], v = ev[i];
        if (dep[u] != dep[v]) continue;   // 树边两端深度差 1; 只有环的横边同深度
        int x = u, y = v, h = 0;
        while (x != y) { x = fa[x]; y = fa[y]; ++h; }
        cycTop[nc] = x;                   // 环顶
        cycOff[nc] = chainCnt;
        cycH[nc] = h;
        // A 链: u = a_h, 沿 fa 上去
        x = u;
        int px = v;
        for (int t = h; t >= 1; --t) {
            chainBuf[chainCnt + t - 1] = x;
            isCh[x] = 1;
            son[x] = px;
            px = x;
            x = fa[x];
        }
        chainCnt += h;
        // B 链: v = b_h
        y = v;
        int py = u;
        for (int t = h; t >= 1; --t) {
            chainBuf[chainCnt + t - 1] = y;
            isCh[y] = 1;
            son[y] = py;
            py = y;
            y = fa[y];
        }
        chainCnt += h;
        nc++;
    }

    // 以某点为环顶的环列表
    int *cycHead = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    for (int i = 0; i <= n; i++) cycHead[i] = -1;
    int *cycNext = (int *)malloc(sizeof(int) * (size_t)(nc > 0 ? nc : 1));
    for (int c = 0; c < nc; c++) {
        cycNext[c] = cycHead[cycTop[c]];
        cycHead[cycTop[c]] = c;
    }

    // ---------- 3) DFS 序: son 放最后访问 ----------
    int *dfn = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    int *mxd = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    int timer = 0;
    {
        int *cStart = (int *)malloc(sizeof(int) * (size_t)(n + 2));
        int *cList = (int *)malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
        int *cCnt = (int *)calloc((size_t)(n + 1), sizeof(int));
        for (int v = 2; v <= n; v++) cCnt[fa[v]]++;
        cStart[1] = 0;
        for (int w = 1; w <= n; w++) cStart[w + 1] = cStart[w] + cCnt[w];
        int *cp = (int *)malloc(sizeof(int) * (size_t)(n + 2));
        for (int i = 0; i <= n + 1; i++) cp[i] = cStart[i];
        for (int v = 2; v <= n; v++) cList[cp[fa[v]]++] = v;

        int *stk = (int *)malloc(sizeof(int) * (size_t)(4 * n + 8));
        int sp = 0;
        stk[sp++] = (1 << 1);   // phase 0 = 进入
        while (sp > 0) {
            int cur = stk[--sp];
            int w = cur >> 1, phase = cur & 1;
            if (phase == 0) {
                dfn[w] = ++timer;
                stk[sp++] = (w << 1) | 1;
                for (int i = cStart[w + 1] - 1; i >= cStart[w]; --i) {
                    int u = cList[i];
                    if (u != son[w]) stk[sp++] = (u << 1);
                }
            } else {
                mxd[w] = timer;     // 进入 son 子树之前: [dfn, mxd] 就是子仙人掌
                if (son[w] != 0 && fa[son[w]] == w) stk[sp++] = (son[w] << 1);
            }
        }
        free(cp);
        free(cCnt);
        free(cList);
        free(cStart);
        free(stk);
    }

    // ---------- 4) 可持久化 bitset: 每个 x 一份「要翻转的点集」 ----------
    // mask 编号: 0 = 空集; 1+2(x-1) = SP(x); 1+2(x-1)+1 = LP(x);
    //            1+2n+2c = 环 c 的 B 侧链, +1 = A 侧链
    int nwords = (n >> 6) + 2;
    int nrows = (nwords + ROW_WORDS - 1) / ROW_WORDS;
    size_t maskTotal = 1 + 2 * (size_t)n + 2 * (size_t)nc;
    u64 **rowPtr = (u64 **)malloc(maskTotal * (size_t)nrows * sizeof(u64 *));
    size_t poolBlocks = 4 * (size_t)n + 2 * (size_t)nc + 64;
    u64 *pool = (u64 *)malloc(sizeof(u64) * (size_t)ROW_WORDS * poolBlocks);
    size_t poolUsed = 1;
    u64 *zeroRow = pool;
    memset(zeroRow, 0, sizeof(u64) * ROW_WORDS);
    for (size_t i = 0; i < maskTotal * (size_t)nrows; i++) rowPtr[i] = zeroRow;

    // 取 mask 的行指针头部
    #define ROWS_OF(idx) (rowPtr + (size_t)(idx) * (size_t)nrows)
    // dst = src ∪ pos[0..cnt)   (逐行 copy-on-write, 保证 src 不被改)
    auto derive = [&](size_t dstIdx, size_t srcIdx, const int *pos, int cnt) {
        u64 **dst = ROWS_OF(dstIdx);
        u64 **src = ROWS_OF(srcIdx);
        memcpy(dst, src, sizeof(u64 *) * (size_t)nrows);
        for (int k = 0; k < cnt; k++) {
            int p = pos[k];
            int r = p >> 11;
            if (dst[r] == src[r]) {
                u64 *nb = pool + (size_t)ROW_WORDS * poolUsed;
                ++poolUsed;
                memcpy(nb, src[r], sizeof(u64) * ROW_WORDS);
                dst[r] = nb;
            }
            dst[r][(p >> 6) & (ROW_WORDS - 1)] |= 1ULL << (p & 63);
        }
    };
    // dst = src ∪ {p}
    auto derive1 = [&](size_t dstIdx, size_t srcIdx, int p) {
        u64 **dst = ROWS_OF(dstIdx);
        u64 **src = ROWS_OF(srcIdx);
        memcpy(dst, src, sizeof(u64 *) * (size_t)nrows);
        int r = p >> 11;
        u64 *nb = pool + (size_t)ROW_WORDS * poolUsed;
        ++poolUsed;
        memcpy(nb, src[r], sizeof(u64) * ROW_WORDS);
        nb[(p >> 6) & (ROW_WORDS - 1)] |= 1ULL << (p & 63);
        dst[r] = nb;
    };
    #define SP_IDX(x) (1 + 2 * (size_t)((x) - 1))
    #define LP_IDX(x) (1 + 2 * (size_t)((x) - 1) + 1)

    int *posBuf = (int *)malloc(sizeof(int) * (size_t)(n + 1));

    for (int i = 0; i < oc; i++) {
        int x = ord[i];
        if (x == 1) {
            derive1(SP_IDX(1), 0, dfn[1]);
            derive1(LP_IDX(1), 0, dfn[1]);
        } else {
            derive1(SP_IDX(x), SP_IDX(fa[x]), dfn[x]);
            if (!isCh[x]) derive1(LP_IDX(x), LP_IDX(fa[x]), dfn[x]);
        }
        // 以 x 为环顶的每个环: 造两条侧链 + 两条链上的 LP
        for (int c = cycHead[x]; c != -1; c = cycNext[c]) {
            int h = cycH[c];
            int *A = chainBuf + cycOff[c];
            int *B = A + h;
            size_t iB = 1 + 2 * (size_t)n + 2 * (size_t)c;   // {b_1..b_h} ∪ LP(z)
            size_t iA = iB + 1;                              // {a_1..a_h} ∪ LP(z)
            for (int j = 0; j < h; j++) posBuf[j] = dfn[B[j]];
            derive(iB, LP_IDX(x), posBuf, h);
            for (int j = 0; j < h; j++) posBuf[j] = dfn[A[j]];
            derive(iA, LP_IDX(x), posBuf, h);
            derive1(LP_IDX(A[h - 1]), iB, dfn[A[h - 1]]);
            for (int i2 = h - 2; i2 >= 0; --i2)
                derive1(LP_IDX(A[i2]), LP_IDX(A[i2 + 1]), dfn[A[i2]]);
            derive1(LP_IDX(B[h - 1]), iA, dfn[B[h - 1]]);
            for (int j2 = h - 2; j2 >= 0; --j2)
                derive1(LP_IDX(B[j2]), LP_IDX(B[j2 + 1]), dfn[B[j2]]);
        }
    }
    free(posBuf);

    // ---------- 5) 处理操作 ----------
    // st 的 bit p = 1 表示黑; 初始全黑 => bit 1..n 全 1
    u64 *st = (u64 *)calloc((size_t)nrows * ROW_WORDS, sizeof(u64));
    for (int p = 1; p <= n; p++) st[p >> 6] |= 1ULL << (p & 63);

    char *obuf = (char *)malloc((size_t)q * 8 + 64);
    size_t olen = 0;

    for (int qi = 0; qi < q; qi++) {
        int op = readInt(), x = readInt();
        if (op == 3) {
            int l = dfn[x], r = mxd[x];
            int lw = l >> 6, rw = r >> 6;
            long long ans;
            if (lw == rw) {
                u64 lo = ~0ULL << (l & 63);
                u64 hi = ~0ULL >> (63 - (r & 63));
                ans = __builtin_popcountll(st[lw] & lo & hi);
            } else {
                ans = __builtin_popcountll(st[lw] & (~0ULL << (l & 63)));
                ans += __builtin_popcountll(st[rw] & (~0ULL >> (63 - (r & 63))));
                for (int i = lw + 1; i < rw; i++) ans += __builtin_popcountll(st[i]);
            }
            char tmp[24];
            int tl = 0;
            if (ans == 0) {
                tmp[tl++] = '0';
            } else {
                while (ans > 0) {
                    tmp[tl++] = (char)('0' + (int)(ans % 10));
                    ans /= 10;
                }
            }
            while (tl > 0) obuf[olen++] = tmp[--tl];
            obuf[olen++] = '\n';
        } else {
            size_t mi = (op == 1) ? SP_IDX(x) : LP_IDX(x);
            u64 **mk = ROWS_OF(mi);
            for (int r = 0; r < nrows; r++) {
                u64 *rp = mk[r];
                if (rp == zeroRow) continue;
                u64 *sw = st + (size_t)r * ROW_WORDS;
                for (int j = 0; j < ROW_WORDS; j++) sw[j] ^= rp[j];
            }
        }
    }
    fwrite(obuf, 1, olen, stdout);
    return 0;
}
