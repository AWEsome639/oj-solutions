// LOJ 6068 「2017 山东一轮集训 Day4」棋盘
//
// ============================== 题意 ==============================
// n*n 棋盘, '.' 为空位, '#' 为障碍。两个空位 (x,y),(u,v) 能互相攻击
//   <=> (x=u 或 y=v) 且两者之间(同行/同列的那一段)没有障碍。
// q 次询问, 每次给 k: 选 k 个空位放棋子, 求"互相攻击的棋子对数"最小值。
// 数据: n <= 50, q <= 1e4, k <= 空位总数 E (E <= 2500)。无模数。
// 时限 1000 ms / 内存 512 MiB (LOJ judgeInfo)。
//
// ============================== 建模 ==============================
// 把每行里连续的一段 '.' 叫"横段", 每列里连续的一段 '.' 叫"竖段"
// (以障碍为分隔)。每个空位恰属于一个横段和一个竖段。
//
// 观察 1: 两枚棋子能互相攻击 <=> 它们同属一个横段或同属一个竖段。
//   证明: 若 x=u 且 y!=v, "之间的所有位置均不是障碍" 恰好等价于
//         (x,min(y,v))..(x,max(y,v)) 整段无 '#', 即二者在同一横段内;
//         y=v 时同理是同一竖段; x=u 且 y=v 是同一格, 两枚棋子不可能同格;
//         同行同列同时成立的格子必为同一格, 故两类不重不漏。
//
// 观察 2: 设横段 i 放了 t_i 枚、竖段 j 放了 s_j 枚, 则
//   攻击对数 = sum_i C(t_i,2) + sum_j C(s_j,2), 且 sum t_i = sum s_j = k。
//   每枚棋子对横段、对竖段的贡献互相独立, 只由所在段已放枚数决定。
//
// 于是问题 = 在二分图 G=(横段∪竖段, 边=空位) 上选恰好 k 条边, 使
//   sum_v C(deg(v),2) 最小 —— 顶点"凸费用"的选边问题, 用最小费用流求解。
//
// ========================= 凸费用流建模与正确性 =========================
// C(d,2) = 0+1+...+(d-1), 即一个段上第 m 枚棋子(1-indexed)的边际费用是 m-1。
// 教材构造: 对横段 i (长度 L_i) 建 L_i 条 S->i 的平行边, 容量 1、费用
//   0,1,...,L_i-1; 每个空位建 i->j 容量 1 费用 0 的边; 每个竖段 j 建 L_j 条
//   j->T 的平行边, 容量 1、费用 0..L_j-1。
//
// 正确性(两个方向):
// (a) 任取 k 空位集合, 对横段 i 把它的 t_i 个单位分别走费用 0..t_i-1 的
//     平行边, 竖段同理, 得 k 单位整流量, 费用恰为 sum C(t_i,2)+sum C(s_j,2)。
//     故 最小费用 <= 最优攻击对数。
// (b) 任一 k 单位整流量: 容量 1 保证每条空位边至多用一次, 故恰对应 k 个
//     不同空位; 流入横段 i 的流量 d_i 条容量 1 平行边的费用之和
//     >= 0+1+...+(d_i-1) = C(d_i,2) (费用非负, 最小的一批必是前缀),
//     竖段同理。故 最小费用 >= 最优攻击对数。两个方向合并即取等。
//
// 所有 k 的答案: 费用非负, 用"势函数 + Dijkstra"的单位增广 SSP。由最小费用
//   流的凸性, 第 k 次增广(每次 1 单位)后的累计费用就是"恰好 k 枚"的最优值。
//   一次跑满 E 个单位得到 ans[0..E], 询问离线 O(1) 回答; ans[0]=0。
//
// ====================== 实现: 去掉平行边的等价变形 ======================
// 直接建 L_i 条平行边是 O(n^2) 级别但仍可过; 这里做一个可证明等价的压缩:
// 因为代价非负且每次只增广 1 单位:
//   (i) 最短路不会回到源点: 势更新后所有残量边 reduced cost >= 0, 而
//       dist[S] 恒 0, 不可能被再改进; 同理不会从汇点出发。故 S->i 的
//       反向边(i->S) 与 T 的出边永远用不到。
//   (ii) 于是段 i 的 L_i 条平行边只会"按费用从小到大"依次被用掉: 第 m 次
//       用到横段 i 时付的必是 m-1。把 L_i 条平行边换成"费用 = 已放枚数
//       usedH[i]"的单条动态边, 每次增广后 usedH[i]++, 下一次自动付新的
//       边际费用 —— 与平行边残量图中"可用的最便宜那条"完全一致, 逐步
//       归纳即得两图每次增广后的可用最短路集合相同, 故答案相同。
//       新费用比旧费用大, 松弛用的 reduced cost 只会更非负, Dijkstra 仍成立。
//   (iii) 空位边 i->j 容量 1 费用 0; 它的反向边 j->i 费用 0, 表示"把已放的
//       这个棋子撤掉换别处"(交换/重匹配)。这条反向边是达到最优所必需的:
//       没有它, 单位增广只能做"增量匹配", 会卡在次优解(变异 M5 实测出错)。
// 图: 横段点 0..p-1, 竖段点 p..p+q-1, S=p+q, T=p+q+1。
//   S -> i: 费用 usedH[i], 可用当 usedH[i] < L_i   (动态边际费用)
//   i -> p+j: 费用 0, 仅当空位 (i,j) 未放        (放子)
//   p+j -> i: 费用 0, 仅当空位 (i,j) 已放        (撤销, 交换)
//   p+j -> T: 费用 usedV[j], 可用当 usedV[j] < L_j
//
// ============================== 复杂度 ==============================
// 建图 O(n^2)。至多 E 次增广, 每次 Dijkstra: 扫描 O(E + p + q) 条边,
//   O((E+p+q) log(p+q)) 时间 (V = p+q+2 <= 2E+2 <= 5002)。
// 总计 O(E(E+p+q) log(E)) <= 约 2e7 量级; 实测 50x50 最坏 ~60ms。
// 询问 O(q), 空间 O(n^2 + E)。
//
// ============================== 易错点 ==============================
// * 段必须被障碍切断: 样例第 2 行全 '#' 会把每列的竖段切开,
//   {(1,4)} 与 {(3,4),(4,4)} 是两个不同竖段。
// * 累计费用用 long long(上界 2*50*C(50,2)=122500, 仍用 long long 兜底);
//   本解法没有任何位移运算(不存在 int >> b、b>=32 的 UB 问题)。
// * 空位数为 0 时只有 k=0 合法, 直接输出 0; 查询可能重复, 离线数组 O(1) 答。
// * 题面保证 k <= 空位数; 读取处若越界只截断一次以防数组越界 UB,
//   合法输入下不触发(不是对算法数值的静默 clamp)。
#include <bits/stdc++.h>
using namespace std;

static const int INF = 0x3f3f3f3f;

int main() {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;
    vector<string> board(n);
    for (int i = 0; i < n; i++) {
        char buf[128];
        if (scanf("%127s", buf) != 1) return 0;
        board[i] = buf;
    }

    // ---- 切横段 / 竖段 (以障碍为分隔) ----
    vector<vector<int> > hid(n, vector<int>(n, -1));
    vector<vector<int> > vid(n, vector<int>(n, -1));
    vector<int> hlen, vlen;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; ) {
            if (board[i][j] == '#') { j++; continue; }
            int id = (int)hlen.size();
            hlen.push_back(0);
            int k = j;
            while (k < n && board[i][k] == '.') { hid[i][k] = id; hlen[id]++; k++; }
            j = k;
        }
    }
    for (int j = 0; j < n; j++) {
        for (int i = 0; i < n; ) {
            if (board[i][j] == '#') { i++; continue; }
            int id = (int)vlen.size();
            vlen.push_back(0);
            int k = i;
            while (k < n && board[k][j] == '.') { vid[k][j] = id; vlen[id]++; k++; }
            i = k;
        }
    }
    const int p = (int)hlen.size();
    const int q = (int)vlen.size();

    // ---- 空位编号, 并挂到所属横段/竖段的邻接表上 ----
    vector<int> cellH, cellV;
    vector<vector<int> > hCells(p), vCells(q);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (board[i][j] == '.') {
                int c = (int)cellH.size();
                cellH.push_back(hid[i][j]);
                cellV.push_back(vid[i][j]);
                hCells[hid[i][j]].push_back(c);
                vCells[vid[i][j]].push_back(c);
            }
    const int E = (int)cellH.size();

    // ---- 读询问 ----
    int qn = 0;
    if (scanf("%d", &qn) != 1) return 0;
    vector<int> queries(qn);
    int maxK = 0;
    for (int i = 0; i < qn; i++) {
        if (scanf("%d", &queries[i]) != 1) return 0;
        if (queries[i] > maxK) maxK = queries[i];
        // 题面保证 k <= 空位数; 仅防非法输入导致越界, 合法输入不改变答案。
        if (queries[i] > E) queries[i] = E;
    }
    if (maxK > E) maxK = E;

    const int S = p + q;
    const int T = p + q + 1;
    const int N = p + q + 2;

    vector<int> h(N, 0);            // 势函数
    vector<int> dist(N, INF);
    vector<int> prevV(N, -1), prevE(N, -1); // 最短路回溯
    vector<char> usedCell(E, 0);    // 该空位当前是否放了棋子
    vector<int> usedH(p, 0), usedV(q, 0);   // 各段已放枚数 = 当前边际费用

    // 手写二叉堆(固定容量, 避免每次 Dijkstra 动态分配)。
    // 每次 Dijkstra 的松弛次数 <= 扫描边数 <= p + 2E + q <= 7500 < 16384。
    struct Heap {
        int k[1 << 14], v[1 << 14], sz;
        void init() { sz = 0; }
        void push(int key, int node) {
            int i = ++sz;
            while (i > 1 && k[i >> 1] > key) { k[i] = k[i >> 1]; v[i] = v[i >> 1]; i >>= 1; }
            k[i] = key; v[i] = node;
        }
        int pop(int &outKey) {
            outKey = k[1];
            int res = v[1];
            int key = k[sz], node = v[sz];
            sz--;
            if (sz > 0) {
                int i = 1;
                while (true) {
                    int c = i << 1;
                    if (c > sz) break;
                    if (c + 1 <= sz && k[c + 1] < k[c]) c++;
                    if (k[c] >= key) break;
                    k[i] = k[c]; v[i] = v[c]; i = c;
                }
                k[i] = key; v[i] = node;
            }
            return res;
        }
    } hp;

    vector<long long> ans(maxK + 1, 0);
    long long total = 0;
    int flow = 0;

    while (flow < maxK) {
        // ---------- Dijkstra(带势, 只走残量边) ----------
        fill(dist.begin(), dist.end(), INF);
        fill(prevV.begin(), prevV.end(), -1);
        fill(prevE.begin(), prevE.end(), -1);
        hp.init();
        dist[S] = 0;
        hp.push(0, S);
        while (hp.sz) {
            int d = 0;
            int u = hp.pop(d);
            if (d != dist[u]) continue;      // 过期堆项
            if (u == S) {
                // 源点 -> 横段 i: 费用 = 该横段已放枚数(第 m 枚边际 m-1)
                for (int i = 0; i < p; i++) {
                    if (usedH[i] >= hlen[i]) continue;
                    int nd = d + usedH[i] + h[S] - h[i];
                    if (nd < dist[i]) {
                        dist[i] = nd; prevV[i] = S; prevE[i] = -1; hp.push(nd, i);
                    }
                }
            } else if (u < p) {
                // 横段 -> 竖段: 只能走"还没放棋子"的空位, 费用 0
                const vector<int> &cs = hCells[u];
                for (size_t t = 0; t < cs.size(); t++) {
                    int c = cs[t];
                    if (usedCell[c]) continue;
                    int v = p + cellV[c];
                    int nd = d + h[u] - h[v];
                    if (nd < dist[v]) {
                        dist[v] = nd; prevV[v] = u; prevE[v] = c; hp.push(nd, v);
                    }
                }
            } else if (u < p + q) {
                // 竖段: 反向走"已放棋子"的空位(撤销/交换), 费用 0
                const vector<int> &cs = vCells[u - p];
                for (size_t t = 0; t < cs.size(); t++) {
                    int c = cs[t];
                    if (!usedCell[c]) continue;
                    int hh = cellH[c];
                    int nd = d + h[u] - h[hh];
                    if (nd < dist[hh]) {
                        dist[hh] = nd; prevV[hh] = u; prevE[hh] = c; hp.push(nd, hh);
                    }
                }
                // 竖段 -> 汇点: 费用 = 该竖段已放枚数
                int j = u - p;
                if (usedV[j] < vlen[j]) {
                    int nd = d + usedV[j] + h[u] - h[T];
                    if (nd < dist[T]) {
                        dist[T] = nd; prevV[T] = u; prevE[T] = -1; hp.push(nd, T);
                    }
                }
            }
        }
        if (dist[T] == INF) break;           // k <= E 时不会发生
        for (int v = 0; v < N; v++)
            if (dist[v] != INF) h[v] += dist[v];

        // ---------- 沿最短路增广 1 单位(所有边容量都是 1) ----------
        int v = T;
        while (v != S) {
            if (v == T) {                    // 竖段 -> 汇点
                int u = prevV[T];
                total += usedV[u - p];
                usedV[u - p]++;
                v = u;
                continue;
            }
            if (prevV[v] == S) {             // 源点 -> 横段
                total += usedH[v];
                usedH[v]++;
                v = S;
                continue;
            }
            int c = prevE[v];
            if (v >= p) usedCell[c] = 1;     // 横段 -> 竖段: 占用该格
            else        usedCell[c] = 0;     // 竖段 -> 横段: 释放该格
            v = prevV[v];
        }
        flow++;
        ans[flow] = total;
    }

    // ---- 输出(询问离线 O(1)) ----
    string out;
    out.reserve((size_t)qn * 8);
    for (int i = 0; i < qn; i++) {
        out += to_string(ans[queries[i]]);
        out += '\n';
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
