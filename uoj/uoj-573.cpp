// UOJ #573 【CSP-S 2020】贪吃蛇
// 标准 IO（附件只有 4 组数据样例，无 .h/grader.cpp）=> 自带 main
// 做法：双端队列 O(n)。第一阶段贪心吃；新蛇一旦成为严格最弱则进入第二阶段，
//       第二阶段（链式）答案只由链长 t 的奇偶决定：ans = m - (t & 1)。
// 强度序：值大者强；值相同则编号大者强 => 排序键 (a, id)。
#include <cstdio>
#include <cstdlib>
#include <cstring>

static const int MAXN = 1000000 + 5;
static int av[MAXN];  // 当前（跨组累积修改后的）体力
static int bv[MAXN];  // 本组模拟用的工作副本
static int s1[MAXN];  // 原始蛇：按 (a,id) 升序，队头最弱、队尾最强
static int s2[MAXN];  // 新生蛇：按创造顺序入队尾，值单调不增 => 队头最强、队尾最弱
static int ansArr[16];

// ---------------- 快速读入 ----------------
static char ibuf[1 << 22];
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (!ilen) return -1;
    }
    return (int)(unsigned char)ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return 0;
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
// ---------------- 输出 ----------------
static char obuf[1 << 16];
static int opos = 0;
static inline void outc(char c) {
    if (opos == (int)sizeof(obuf)) { fwrite(obuf, 1, opos, stdout); opos = 0; }
    obuf[opos++] = c;
}
static inline void outInt(int x) {
    char t[16]; int n = 0;
    if (x == 0) t[n++] = '0';
    while (x > 0) { t[n++] = (char)('0' + x % 10); x /= 10; }
    while (n > 0) outc(t[--n]);
    outc('\n');
}

// ---------------- 模拟 ----------------
static int L1, R1, L2, R2;  // 双端队列，半开区间 [L,R)

// 强于？
static inline bool stronger(int va, int ia, int vb, int ib) {
    return va > vb || (va == vb && ia > ib);
}
static inline int popMax() {
    if (L1 == R1) return s2[L2++];
    if (L2 == R2) return s1[--R1];
    int a = s1[R1 - 1], b = s2[L2];
    if (stronger(bv[a], a, bv[b], b)) { --R1; return a; }
    ++L2; return b;
}
static inline int popMin() {
    if (L1 == R1) return s2[--R2];
    if (L2 == R2) return s1[L1++];
    int a = s1[L1], b = s2[R2 - 1];
    if (stronger(bv[a], a, bv[b], b)) { --R2; return b; }  // b 更弱
    ++L1; return a;
}
static inline int peekMin() {
    if (L1 == R1) return s2[R2 - 1];
    if (L2 == R2) return s1[L1];
    int a = s1[L1], b = s2[R2 - 1];
    return stronger(bv[a], a, bv[b], b) ? b : a;
}
// id 是否严格最弱（活着 >= 2 时调用）
static inline bool isStrictWeakest(int id) {
    int mn = peekMin();
    return stronger(bv[mn], mn, bv[id], id);
}

static int simulate(int n) {
    L1 = 0; R1 = n; L2 = 0; R2 = 0;
    for (int i = 0; i < n; i++) s1[i] = i + 1;  // 输入保证 a 不降 => 编号升序即强度升序
    int alive = n;
    while (alive >= 2) {
        int mx = popMax();
        int mn = popMin();
        bv[mx] -= bv[mn];
        --alive;
        if (alive == 1) return 1;  // 只剩吃者
        if (isStrictWeakest(mx)) {
            // ---- 第二阶段 ----
            s2[R2++] = mx;              // 新蛇入队尾（最弱）
            int m = alive + 1, t = 1;   // m: 进入第二阶段时的存活数（含刚被吃的）；t: 假想全吃链长
            while (alive >= 2) {
                int w = s2[R2 - 1];  // 当前最弱 = 上一步的新蛇
                int mxc = popMax();
                --R2;                // 弹出 w
                bv[mxc] -= bv[w];
                --alive; ++t;
                if (alive == 1) break;              // 终态：只剩一条
                if (!isStrictWeakest(mxc)) break;   // 终态：新蛇不再最弱 => 安全
                s2[R2++] = mxc;
            }
            return m - (t & 1);
        }
        s2[R2++] = mx;
    }
    return 1;
}

int main() {
    int T = readInt();
    int n = 0;
    for (int tc = 0; tc < T; tc++) {
        if (tc == 0) {
            n = readInt();
            for (int i = 1; i <= n; i++) av[i] = readInt();
        } else {
            int k = readInt();
            for (int j = 0; j < k; j++) {
                int x = readInt(), y = readInt();
                av[x] = y;
            }
        }
        memcpy(bv, av, sizeof(int) * (size_t)(n + 1));
        ansArr[tc] = simulate(n);
    }
    for (int tc = 0; tc < T; tc++) outInt(ansArr[tc]);
    if (opos) fwrite(obuf, 1, opos, stdout);
    return 0;
}
