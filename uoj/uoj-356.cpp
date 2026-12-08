// UOJ #356 【JOISC2017】Port Facility
// 两个栈分配方案数. 区间 i,j 交叉 (l_i<l_j<r_i<r_j) <=> 必须分到不同栈.
// 答案 = 交叉图连通分量数 c 时 2^c, 非二分则 0.
// O(n a(n)): 扫描时间轴, 用栈(实为双向链表)的"块"表示被强制同色的连续开区间.
#include <cstdio>
#include <cstdlib>
#include <cstring>

static const int MOD = 1000000007;

static char *ib;
static size_t ip, il;

static inline void readAll() {
    size_t cap = 1u << 22, len = 0;
    ib = (char *)malloc(cap);
    if (!ib) { exit(0); }
    for (;;) {
        if (len + (1u << 16) > cap) {
            cap <<= 1;
            char *nb = (char *)realloc(ib, cap);
            if (!nb) { exit(0); }
            ib = nb;
        }
        size_t got = fread(ib + len, 1, cap - len, stdin);
        if (got == 0) break;
        len += got;
    }
    il = len;
    ip = 0;
}

static int readInt() {
    while (ip < il) {
        char c = ib[ip];
        if (c >= '0' && c <= '9') break;
        ip++;
    }
    int x = 0;
    while (ip < il) {
        char c = ib[ip];
        if (c < '0' || c > '9') break;
        x = x * 10 + (c - '0');
        ip++;
    }
    return x;
}

/* ---------- 带奇偶的并查集 (颜色 0/1) ---------- */
static int *dpar;
static unsigned char *dval; /* parity from x to parent */
static int *dsz;

static int findp(int x) {
    int r = x;
    unsigned char px = 0;
    while (dpar[r] != r) { px ^= dval[r]; r = dpar[r]; }
    /* px = parity(x -> r), 路径压缩 */
    int cur = x;
    unsigned char curp = px;
    while (dpar[cur] != cur) {
        int nx = dpar[cur];
        unsigned char w = dval[cur];
        dpar[cur] = r;
        dval[cur] = curp;
        curp ^= w;
        cur = nx;
    }
    return r;
}

/* color[a] ^ color[b] = w ; 返回 false 表示冲突 */
static bool unite(int a, int b, int w) {
    int ra = findp(a), rb = findp(b);
    unsigned char pa = dval[a], pb = dval[b];
    if (ra == rb) return (int)(pa ^ pb) == w;
    unsigned char t = (unsigned char)(pa ^ pb ^ (unsigned char)w);
    if (dsz[ra] < dsz[rb]) { int tmpi = ra; ra = rb; rb = tmpi; }
    dpar[rb] = ra;
    dval[rb] = t;
    dsz[ra] += dsz[rb];
    return true;
}

/* ---------- 块 (被强制同色的连续开区间) ---------- */
static int *bPar, *bTop, *bBot, *bCnt;
static int *nxtB, *prvB;
static int *pDn, *pUp; /* 块内上下相邻区间 */
static int *blk;       /* 区间所属块 (惰性, 用 bPar 解析) */

static int findb(int x) {
    int r = x;
    while (bPar[r] != r) r = bPar[r];
    while (bPar[x] != r) { int nx = bPar[x]; bPar[x] = r; x = nx; }
    return r;
}

static int *EV;              /* 时间 -> 区间编号 */
static unsigned char *CL;    /* 时间 -> 是否出栈事件 */

int main() {
    readAll();
    if (ip >= il) return 0;
    int n = readInt();
    if (n <= 0) { printf("0\n"); return 0; }

    int m = n + 1;
    dpar = (int *)malloc(sizeof(int) * m);
    dval = (unsigned char *)malloc(sizeof(unsigned char) * m);
    dsz = (int *)malloc(sizeof(int) * m);
    bPar = (int *)malloc(sizeof(int) * m);
    bTop = (int *)malloc(sizeof(int) * m);
    bBot = (int *)malloc(sizeof(int) * m);
    bCnt = (int *)malloc(sizeof(int) * m);
    nxtB = (int *)malloc(sizeof(int) * m);
    prvB = (int *)malloc(sizeof(int) * m);
    pDn = (int *)malloc(sizeof(int) * m);
    pUp = (int *)malloc(sizeof(int) * m);
    blk = (int *)malloc(sizeof(int) * m);

    int T = 2 * n + 1;
    EV = (int *)calloc((size_t)T, sizeof(int));
    CL = (unsigned char *)calloc((size_t)T, 1);
    if (!dpar || !dval || !dsz || !bPar || !bTop || !bBot || !bCnt || !nxtB ||
        !prvB || !pDn || !pUp || !blk || !EV || !CL) {
        printf("0\n");
        return 0;
    }

    bool badInput = false;
    for (int i = 1; i <= n; i++) {
        int l = readInt(), r = readInt();
        /* 数据保证 1<=l<r<=2n 且端点互不相同; 越界直接判非法(防御, 正常数据不触发) */
        if (l < 1 || r > 2 * n || l >= r || EV[l] != 0 || EV[r] != 0) { badInput = true; break; }
        EV[l] = i; /* 入栈 */
        EV[r] = -i; /* 出栈 */
    }

    for (int i = 1; i <= n; i++) {
        dpar[i] = i; dval[i] = 0; dsz[i] = 1;
        bPar[i] = i; bCnt[i] = 0;
        nxtB[i] = 0; prvB[i] = 0;
        pDn[i] = 0; pUp[i] = 0;
    }

    int tail = 0;
    bool bad = false;
    if (badInput) { printf("0\n"); return 0; }

    for (int t = 1; t <= 2 * n; t++) {
        int id = EV[t];
        if (id == 0) continue;
        if (id > 0) { /* 入栈: 新块挂到链表尾 */
            int i = id;
            blk[i] = i;
            bTop[i] = i; bBot[i] = i; bCnt[i] = 1;
            if (tail) { nxtB[tail] = i; prvB[i] = tail; }
            tail = i;
        } else { /* 出栈 */
            int i = -id;
            int b = findb(blk[i]);
            /* i 必须是所在块的最高点, 否则: 同块强制同色 + 与 i 交叉强制异色 => 无解 */
            if (bTop[b] != i) { bad = true; break; }

            int above = nxtB[b];
            if (above) {
                /* 把 i 之上的所有块合并成一个块 surv (彼此强制同色), 并与 i 强制异色 */
                int surv = findb(above);
                int cur = nxtB[surv];
                while (cur) {
                    int cb = findb(cur);
                    /* 同色约束: survivor 与 cur */
                    if (!unite(bTop[surv], bTop[cb], 0)) { bad = true; break; }
                    /* 块内链表拼接: surv 在上, cur 在下 => cur 挂到 surv 之前 */
                    /* 这里 surv 是上方块, cur 在 surv 之上更靠上 */
                    pUp[bTop[surv]] = bBot[cb];
                    pDn[bBot[cb]] = bTop[surv];
                    bTop[surv] = bTop[cb];
                    bCnt[surv] += bCnt[cb];
                    bPar[cb] = surv;
                    int nx = nxtB[cb];
                    nxtB[cb] = 0; prvB[cb] = 0;
                    cur = nx;
                }
                if (bad) break;
                /* i 与上方块整体异色 */
                if (!unite(i, bTop[surv], 1)) { bad = true; break; }
                /* 链表: b -> surv */
                nxtB[b] = surv; prvB[surv] = b;
                nxtB[surv] = 0;
                tail = surv;
            }

            /* 从块 b 中摘掉 i (i 是 b 的 top) */
            bCnt[b]--;
            bTop[b] = pDn[i];
            if (bCnt[b] == 0) {
                int pv = prvB[b], nx = nxtB[b];
                if (pv) nxtB[pv] = nx;
                if (nx) prvB[nx] = pv; else tail = pv;
                prvB[b] = 0; nxtB[b] = 0;
            }
        }
    }

    if (bad) { printf("0\n"); return 0; }

    /* 连通分量数 -> 2^c */
    int c = 0;
    for (int i = 1; i <= n; i++)
        if (findp(i) == i) c++;

    long long res = 1;
    for (int k = 0; k < c; k++) res = res * 2 % MOD;
    printf("%lld\n", res);
    return 0;
}
