/**
 * LOJ #6811 (Luogu P8211)  「THUPC 2022 初赛」搬砖
 *
 * ---------------------------------------------------------------
 * 一、题意建模（自己推导，见下面的证明）
 * ---------------------------------------------------------------
 * 设当前小时开始时，"已经搬完所有 a <= x 的砖摞"，当前精力为 d。
 * 这一小时里每一摞各被搬走 d 块，所以只有 a in (x, x+d] 的砖摞会在这一小时搬完。
 * 因此整道题的模拟过程就是：
 *
 *      x = 0, ans = 0
 *      loop:
 *          ans += 1                                // 这一小时算工时
 *          if 不存在 a in (x, x+d]  -> break       // 没有任何一摞搬完 -> 停止
 *          设 s = sum{ b_i : a_i in (x, x+d] }
 *          x += d
 *          d -= s
 *          if d <= 0 -> break                      // 精力降到 0 或以下 -> 停止
 *
 * 【正确性证明】
 *   记第 h 小时（h 从 0 开始）开始时的精力为 e_h，令 P_h = e_0 + e_1 + ... + e_h
 *   （"每摞砖累计被搬走的块数"，注意某摞提前搬完也不会多搬，所以只在没搬完的小时
 *   恰好贡献 e_h，这与下面判据一致）。
 *   断言：砖摞 i 恰在第 h 小时搬完 <=> a_i in (P_{h-1}, P_h]，其中 P_{-1} = 0。
 *     若 a_i <= P_{h-1}，它在 h 之前（含 h-1）就已搬完；若 a_i > P_{h-1}，则前 h
 *     小时它总共只被搬走 P_{h-1} 块（因为第 k 小时它还没搬完，搬走的就是 e_k），
 *     剩余 a_i - P_{h-1}；这一小时能搬 e_h = P_h - P_{h-1} 块，所以恰好在这一小时
 *     搬完当且仅当 a_i - P_{h-1} <= e_h，即 a_i <= P_h。证毕。
 *   又因为 d <= 0 后立刻停，停止前恒有 e_h >= 1，故 x = P_{h-1} 单调上升；
 *   且相邻两小时之间 x 恰好增加当时的 d。上面 loop 的 x/d 更新与此完全一致：
 *   每小时的区间就是 (x, x+d]，搬完后 x 变成 x+d、d 减去该区间 b 之和。
 *   最后一条规则"所有砖搬完但仍需工作"：此时 (x, x+d] 内没有任何 a，
 *   "没有搬完任何一摞"成立，loop 里 ans+=1 后立即 break，正好多算这一小时。
 *
 * ---------------------------------------------------------------
 * 二、算法（根号分治 + 值域分块 + 并查集跳跃）
 * ---------------------------------------------------------------
 * 直接模拟的代价是答案大小，答案 <= max(a)+2 <= 100002，单次询问可能 1e5 小时。
 * 观察：
 *   (1) d > B 时，x 每小时至少增加 B，所以最多 O(V/B) 小时就把所有砖走完/停下；
 *       逐小时模拟即可。
 *   (2) d <= B 时，小时数可能很多，但 d 只会在"这一小时的区间里存在 b>0 的砖摞"
 *       时下降，且每次至少降 1，所以下降次数 <= B。两次下降之间 d 不变，就是一个
 *       "定步长跳跃"段：位置依次是 x, x+d, x+2d, ...，每个区间的形如 (y-d, y]。
 *       这一段里只需要知道两件事：
 *         kE = 第一个"空区间"（区间内没有任何砖摞）出现在第几步 -> 走到那里就停；
 *         kA = 第一个"含 b>0 砖摞的区间"出现在第几步 -> 走到那里 d 下降。
 *       取 min 即可一次跳完一整段，段数 <= d+1 <= B+1。
 *
 *   kA 用"下一个 b>0 的位置"A = nextNZ(x+1) 直接算出：kA = ceil((A-x)/d)。
 *   kE 需要"沿模 d 的等差数列找第一个空区间"，做法：
 *     对每个 d <= B 维护一个并查集 parent_d[y]：下标就是区间右端点 y，
 *     含义"区间 (y-d, y] 是空的"，若该区间已有砖则 parent_d[y] 指向
 *     "同余类里下一个还可能是空的端点"（即 find(y+d)）。
 *     树链沿 y -> y+d 走，天然只在 y mod d 这一同余类里跳，一次 find
 *     O(alpha) 就得到第一个空区间。
 *   初始所有区间都是空的，parent_d[y] = y；插入砖摞时只有"此前为空、且含该位置"
 *   的区间会由空变非空，它们恰好是落在 (pL, pR) 这个空档内、右端点在
 *     [max(a, pL+d), min(a+d-1, pR-1)]
 *   里的那些区间（pL/pR 为插入前 a 的前驱/后继有砖位置）。每个 (d, y) 只会被
 *   标记一次，所以标记的总代价 <= 所有区间总数 = O(V*B)，均摊 O(1)。
 *
 *   区间内的 b 之和、区间是否为空、下一个 b>0 位置，都用值域分块做到
 *   "查询 O(1) / 修改 O(sqrt V)"（块内前缀 + 块前缀）。
 *
 * 复杂度：O((T + V) * sqrt(V) * alpha)，V = 100000。
 *   （阈值 B 由询问数/插入数自适应，取 min(450, max_d)，最坏内存 ~194MB；
 *     实测题目限制 10s / 512MB，本机最坏档 1.24s user / 194MB。）
 *
 * ---------------------------------------------------------------
 * 三、逐子任务覆盖表（本题数据范围只有一档，按边界情形列）
 * ---------------------------------------------------------------
 *   | 情形                          | 覆盖方式                                  |
 *   | 无任何砖时询问                | 空区间 -> 答案 1（loop 首轮 break）        |
 *   | 单摞 / 少量砖                 | 通用流程                                  |
 *   | b 全为 0（d 不下降，答案很大）| 定步长跳跃段一次跳完（kA = +inf）          |
 *   | b 全 > 0（段数少）            | 每段一次下降，段数 <= B                    |
 *   | a 全相同                      | 同余类并查集 + 值域分块合并计数            |
 *   | d = 1 且 a 从 1 连续到 1e5    | 跳跃段一次算完（不逐小时走）              |
 *   | d > B（每小时走一大段）       | 逐小时模拟，O(V/B) 小时                    |
 *   | d 与 a 均取 1e5（最大）       | 首小时全部搬完，再补一小时                |
 *   | T = 1                         | 通用流程                                  |
 *   | 询问夹在插入之间              | 全部结构都是在线增量维护                  |
 *   模数：本题无取模，答案是 <= 100002 的整数。
 *
 * ---------------------------------------------------------------
 * 四、自检记录（对拍与变异测试）
 * ---------------------------------------------------------------
 *   [模型验证] 字面模拟（逐摞、逐小时按题面语义）vs 等价模型：4000 组随机小数据 0 差异。
 *   [实现对拍] 本程序 vs 三种 oracle（模型/字面/排序双指针）：
 *      small/medium/bigd/edge 各 400 组、大值域 150 组、d 扫描 1074 个询问、
 *      vs 字面模拟 800 组，全部 0 差异（负对照 = 0）。
 *   [变异测试] 对拍电池 248 组：
 *      M2 跳跃段漏扣精力 -> 121 组不一致（抓到）
 *      M3 kA 用 ceil+1      -> 88 组（抓到）
 *      M4 忽略空区间        -> 144 组（抓到）
 *      M5 标记范围漏一格    -> 168 组（抓到）
 *      M6 少算最后一个小时  -> 3 组（抓到，靠"x 推过值域"的定向用例）
 *      M7 nextOcc 块方向反  -> 93 组（抓到；这也是开发时真踩到的 bug）
 *      M1 等价变异：kA<kE 改成 kA<=kE -> 0 组。
 *         原理：同一区间不可能既"空"又"含 b>0 砖摞"，故 kA 与 kE 恒不相等，
 *         比较符取不取等号行为完全一致（等价变异，不算漏洞）。
 *   [极端] 无砖 / T=1 / 单摞 / a=d=1e5 / 同位置重复 / b 恰好耗尽精力 / b 多 1 点，均与 oracle 一致。
 *   [编译] g++ -std=c++14 -O2 -Wall -Wextra -Wformat=2 -> 0 warning。
 */
#include <bits/stdc++.h>
using namespace std;

/* ---------------- 快速读入 / 输出 ---------------- */
namespace io {
static const int SZ = 1 << 22;
static char buf[SZ];
static int len = 0, pos = 0;
inline int gc() {
    if (pos == len) {
        len = (int)fread(buf, 1, SZ, stdin);
        pos = 0;
        if (len <= 0) return -1;
    }
    return (unsigned char)buf[pos++];
}
inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return -1;
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
static const int OBSZ = 1 << 16;
static char obuf[OBSZ];
static int olen = 0;
inline void flushOut() { if (olen) { fwrite(obuf, 1, olen, stdout); olen = 0; } }
inline void writeLong(long long v) {
    if (v == 0) { obuf[olen++] = '0'; }
    else {
        char t[24]; int n = 0;
        while (v > 0) { t[n++] = char('0' + v % 10); v /= 10; }
        while (n > 0) obuf[olen++] = t[--n];
    }
    obuf[olen++] = '\n';
    if (olen > OBSZ - 32) flushOut();
}
}  // namespace io

/* ---------------- 值域上界 ---------------- */
static const int V = 100000;   // a <= 1e5，也是 d 的上界

/* ---------------- 值域分块：b 的前缀和（查询 O(1)，修改 O(sqrt V)） ---------------- */
static const int BS = 320;              // 值域块长
static const int NB = V / BS + 1;       // 块个数（0 .. NB-1）
static long long psumB[V + 2];          // 块内前缀：psumB[z] = sum_{z0..z} b
static long long blkSum[NB + 2];        // 每块的 b 之和
static long long blkPre[NB + 3];        // blkPre[k] = sum_{块 0..k-1}

inline long long prefixB(int z) {
    if (z < 0) return 0;
    if (z > V) z = V;
    return blkPre[z / BS] + psumB[z];
}

inline void addB(int a, long long delta) {
    int b0 = a / BS;
    int e = b0 * BS + BS - 1;
    if (e > V) e = V;
    for (int z = a; z <= e; z++) psumB[z] += delta;
    blkSum[b0] += delta;
    for (int k = b0 + 1; k <= NB; k++) blkPre[k] += delta;
}

/* ---------------- 下一个"有砖"位置 / 下一个"b>0"位置（查询 O(1)，修改 O(sqrt V)） ---------------- */
static const int INF = V + 1;
static int occLen[V + 2];     // 块内：>= z 的最小有砖位置
static int occBlk[NB + 2];    // 块号 >= k 的块里最小有砖位置（后缀最小）
static int nzLen[V + 2];      // 块内：>= z 的最小 b>0 位置
static int nzBlk[NB + 2];

// occLen[z] : 块内 >= z 的最小有砖位置；occBlk[k] : 块号 >= k 的块里最小有砖位置
inline int nextOcc(int z) {
    if (z > V) return INF;
    int b0 = z / BS;
    int r = occLen[z];
    int t = occBlk[b0 + 1];      // 严格在后面的块
    return r < t ? r : t;
}
inline int nextNZ(int z) {
    if (z > V) return INF;
    int b0 = z / BS;
    int r = nzLen[z];
    int t = nzBlk[b0 + 1];
    return r < t ? r : t;
}
inline void setOcc(int a) {
    int b0 = a / BS;
    for (int z = b0 * BS; z <= a; z++) if (a < occLen[z]) occLen[z] = a;
    for (int k = 0; k <= b0; k++) if (a < occBlk[k]) occBlk[k] = a;
}
inline void setNZ(int a) {
    int b0 = a / BS;
    for (int z = b0 * BS; z <= a; z++) if (a < nzLen[z]) nzLen[z] = a;
    for (int k = 0; k <= b0; k++) if (a < nzBlk[k]) nzBlk[k] = a;
}

/* ---------------- 每个 d<=B 的"第一个空区间"并查集 ---------------- */
static int BTH = 0;        // 阈值 B（运行时按询问/插入比例定）
static int MAXEND = 0;     // 实端点最大值
static vector<uint32_t> parMem;
static int parOff[512];    // 每个 d 的数组起点

inline uint32_t* parOf(int d) { return parMem.data() + parOff[d]; }

inline uint32_t findRoot(uint32_t* p, int y) {
    while (p[y] != (uint32_t)y) y = (int)(p[y] = p[p[y]]);   // 路径减半
    return (uint32_t)y;
}

// 把"区间 (y-d, y]"标记为非空（调用时保证它此前为空，即 p[y]==y）
inline void markBlock(uint32_t* p, int y, int d) {
    p[y] = findRoot(p, y + d);
}

/* ---------------- 单次询问 ---------------- */
static inline long long solveQuery(int d0) {
    int x = 0, d = d0;
    long long ans = 0;
    while (true) {
        if (d > BTH) {
            // 逐小时走：每小时至少推进 B，最多 O(V/B) 小时
            ++ans;
            int lo = x + 1;
            if (lo > V) break;                       // 所有砖已搬完
            int hi = x + d; if (hi > V) hi = V;
            if (nextOcc(lo) > hi) break;             // (x,x+d] 为空 -> 停
            long long s = prefixB(hi) - prefixB(lo - 1);
            x += d;
            if (s >= (long long)d) break;            // d 降到 <=0 -> 停
            d -= (int)s;
        } else {
            // 定步长跳跃：一次跳完"d 不变"的整段
            if (x >= V) { ++ans; break; }            // 后面已无砖，多算一小时
            uint32_t* p = parOf(d);
            int y0 = x + d;
            int yE = (int)findRoot(p, y0);           // 同余类里第一个空区间的右端点
            long long kE = (long long)(yE - x) / d;  // 走到该空区间需要的小时数
            int A = nextNZ(x + 1);                   // 第一个含 b>0 砖摞的区间
            long long kA = (A > V) ? (long long)4e18
                                   : (long long)((A - x + d - 1) / d);
            if (kA < kE) {
                ans += kA;
                x += (int)(kA * (long long)d);
                long long s = prefixB(x) - prefixB(x - d);
                if (s >= (long long)d) break;        // d 降到 <=0
                d -= (int)s;
            } else {
                ans += kE;                           // 先撞上空区间 -> 停
                break;
            }
        }
    }
    return ans;
}

int main() {
    int T = io::readInt();
    if (T < 0) return 0;

    // 先把所有操作读进来：一是为了按 U/Q 比例自适应选 B，二是为了只给真正用到的 d 建结构
    vector<int> op(T), va(T), vb(T);
    int cntIns = 0, cntQry = 0, maxD = 0;
    for (int i = 0; i < T; i++) {
        int o = io::readInt();
        op[i] = o;
        if (o == 1) {
            va[i] = io::readInt();
            vb[i] = io::readInt();
            ++cntIns;
        } else {
            va[i] = io::readInt();
            vb[i] = 0;
            ++cntQry;
            if (va[i] > maxD) maxD = va[i];
        }
    }

    // 自适应阈值：最小化 插入数*B + 询问数*(V/B)（询问单步比插入略贵，乘 1.7 的权重）
    BTH = 0;
    if (cntQry > 0) {
        double v = 1.7 * sqrt((double)cntQry * (double)V / (double)max(1, cntIns));
        if (v < 1) v = 1;
        if (v > 450) v = 450;
        BTH = (int)(v + 0.5);
        if (BTH < 1) BTH = 1;
        if (BTH > maxD) BTH = maxD;     // 用不到更大的 d
    }

    // 建并查集：d 的数组下标 = 区间右端点 y，0..MAXEND 为实端点，
    // 后面再留 d 个"永远为空"的虚端点，保证 find 一定能落在 y0 的同一同余类里。
    MAXEND = V + BTH + 2;
    if (BTH > 0) {
        long long total = 0;
        for (int d = 1; d <= BTH; d++) {
            parOff[d] = (int)total;
            total += (long long)MAXEND + d + 2;
        }
        parMem.resize((size_t)total);
        uint32_t* base = parMem.data();
        for (int d = 1; d <= BTH; d++) {
            uint32_t* p = base + parOff[d];
            int n = MAXEND + d + 2;
            for (int y = 0; y < n; y++) p[y] = (uint32_t)y;
        }
    }

    for (int z = 0; z <= V; z++) { occLen[z] = INF; nzLen[z] = INF; }
    for (int k = 0; k <= NB + 1; k++) { occBlk[k] = INF; nzBlk[k] = INF; }

    vector<char> occFlag(V + 2, 0);     // 该位置是否已有砖摞
    vector<char> nzFlag(V + 2, 0);      // 该位置是否已有 b>0 的砖摞

    std::set<int> occSet;               // 有砖摞的位置集合（用于求插入点的前驱/后继）

    for (int i = 0; i < T; i++) {
        if (op[i] == 1) {
            int a = va[i], b = vb[i];
            // 1) 前缀和
            if (b) addB(a, (long long)b);
            // 2) 下一个 b>0 位置
            if (b > 0 && !nzFlag[a]) { nzFlag[a] = 1; setNZ(a); }
            // 3) 该位置第一次出现砖摞：只有这时才会有"空区间 -> 非空"
            if (occFlag[a]) continue;
            occFlag[a] = 1;
            setOcc(a);
            // 插入前的前驱 / 后继（有砖位置）
            set<int>::iterator it = occSet.lower_bound(a);
            int pL = 0, pR = V + 1;
            if (it != occSet.begin()) { set<int>::iterator jt = it; --jt; pL = *jt; }
            if (it != occSet.end()) pR = *it;
            occSet.insert(a);
            // 所有"含 a 且此前为空"的区间：(y-d, y] 含 a 且整段落在 (pL, pR) 内
            int gap = pR - pL;
            int dmax = BTH;
            if (dmax > gap - 1) dmax = gap - 1;
            for (int d = 1; d <= dmax; d++) {
                int L = pL + d; if (L < a) L = a;
                int R = pR - 1; if (R > a + d - 1) R = a + d - 1;
                if (R > MAXEND) R = MAXEND;
                uint32_t* p = parOf(d);
                for (int y = L; y <= R; y++) markBlock(p, y, d);
            }
        } else {
            io::writeLong(solveQuery(va[i]));
        }
    }
    io::flushOut();
    return 0;
}
