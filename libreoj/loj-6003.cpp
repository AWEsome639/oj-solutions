// LibreOJ #6003 「网络流 24 题」魔术球        （Special Judge：球数须最优，方案任意）
//
// 一、建模
// 球一旦放好不能再移动，所以“用 n 根柱子摆下 1..K”  <=>  把 1..K 划分成不超过 n 条链，
// 同一链上相邻两数之和为完全平方数。造 DAG：点 1..K，边 u->v (u<v) 当且仅当 u+v 是完全平方数。
// 限制 u<v 正好对应“按编号 1,2,3,… 依次放、每次只能放最上面”：链自底向上严格递增，故按编号顺序摆放可行。
//
// 二、定理：DAG 的最小路径覆盖数 = |V| − 二分图最大匹配数
//     （二分图：左 u-、右 u+，每条 DAG 边 u->v 连一条 u- 与 v+ 的边）
// 证：
//  (≤) 取任一匹配 M，|M|=m。把“u- 与 v+ 匹配”读作“v 紧接在 u 之后”。每个点出度<=1（左点至多匹配一次）、
//      入度<=1（右点至多匹配一次），又 DAG 无环 ⇒ 这些接边把 |V| 个点分成若干条互不相交的链，
//      每条接边把两条链并成一条，故恰有 |V|−m 条链。于是最小覆盖数 ≤ |V|−最大匹配。
//  (≥) 取任一路径覆盖，p 条链。收集每条链上的相邻接边，共 Σ(链长−1) = |V|−p 条；它们满足
//      “每点至多一条出边、至多一条入边”，故在二分图中是一个大小为 |V|−p 的匹配 ⇒ 最大匹配 ≥ |V|−p
//      ⇒ p ≥ |V|−最大匹配。两向夹逼，证毕。∎
//      （无环不可省：有环时“出入度<=1”只给出“环＋链”，覆盖数会被算小。）
//
// 三、为什么能增量（本题关键）
// 加入第 k 个球时新增的只有右点 k：新边只可能是 (u,k)（u<k）；左点 k 的出边指向尚不存在的 v>k，故本步无出边。
// 旧匹配在旧图中最大 ⇒ 新图的增广路必以 k 收尾（其余未匹配右点都存在于旧图，只走旧边不可能增广；
// 且 k 不能充当中转点，因为它没有匹配边）。所以每步只需一次“从右点 k 反向”的交替路搜索。
// 于是路径数(k) = k − match(k) 每步只 +0 或 +1；第一个使路径数 > n 的 k 即“摆不下”，答案 k−1。
// 又因每步最多 +1，停在 K 时路径数恰为 n，故正好输出 n 行（代码里对此做了断言，不做静默修补）。
//
// 四、复杂度
// 每球一次搜索，代价 O(右点数 + 访问边数)；边 (u,v) 满足 u+v=s² ⇒ E = O(K·√K)。
// 总 O(K²√K)，K = 1567（n=55）实测 <0.05 s，内存 O(K)。
#include <bits/stdc++.h>
using namespace std;

static int n;
static int matchCnt;                  // 当前二分图最大匹配
static vector<int> matchL, matchR;    // matchL[u]=v：柱子中 v 紧接在 u 之后；matchR[v]=u：v 的前驱是 u
static vector<char> visL;             // 单次搜索内左点访问标记

// 反向交替路：从右点 v 出发回溯，找一条以未匹配左点收尾的增广路。
// 交替路正方向为 u1 --非匹配--> v1 --匹配--> u2 --非匹配--> v2 ... --非匹配--> v(起点)
// 回溯顺序：右点 v -> 非匹配边到左点 u -> 匹配边到 matchL[u] -> ...
// 成功时把 (u, v) 按“正方向”顺序追加进 aug：aug[i] 将被置为匹配边。
static bool dfsRight(int v, vector<pair<int, int> > &aug) {
    // 右点 v 的前驱候选 u 满足 u+v = s^2, 1 <= u <= v-1, 即 v < s^2 <= 2v-1
    int smin = (int)sqrt((double)v);
    while ((long long)smin * smin <= v) ++smin;      // 最小满足 s^2 > v 的 s（浮点误差校正，非 clamp）
    for (int s = smin; (long long)s * s <= 2LL * v - 1; ++s) {
        int u = s * s - v;                            // 1 <= u <= v-1
        if (u == matchR[v]) continue;                 // (u,v) 是匹配边，交替路只能走非匹配边
        if (visL[u]) continue;
        visL[u] = 1;
        if (matchL[u] == -1) {                        // u 未匹配：增广路成功收尾
            aug.push_back(make_pair(u, v));
            return true;
        }
        if (dfsRight(matchL[u], aug)) {               // 沿 u 的匹配边继续回溯
            aug.push_back(make_pair(u, v));
            return true;
        }
    }
    return false;
}

int main() {
    if (scanf("%d", &n) != 1) return 1;
    // 安全上界：n<=55 时最优球数约 1.5k；给足余量以便越界时能报错而不是死循环。
    const int CAP = 200000;
    matchL.assign(CAP + 2, -1);   // 预留越界余量，避免 fill 右端越界（不留 UB）
    matchR.assign(CAP + 2, -1);
    visL.assign(CAP + 2, 0);

    int K = 0;                        // 已确认可放下的最大球数
    matchCnt = 0;
    vector<pair<int, int> > aug;
    for (int k = 1; k <= CAP; ++k) {
        matchR[k] = -1;               // 新增右点 k（未匹配）；左点 k 在本步无出边（v>k 尚不存在）
        aug.clear();
        fill(visL.begin(), visL.begin() + k + 1, 0);
        if (dfsRight(k, aug)) {       // 存在增广路 <=> 覆盖数 / 路径数不增加
            for (size_t i = 0; i < aug.size(); ++i) {
                matchL[aug[i].first] = aug[i].second;
                matchR[aug[i].second] = aug[i].first;
            }
            ++matchCnt;
        }
        if (k - matchCnt > n) {       // 路径数 = k - 匹配数 首次超过 n：k 放不下，答案 k-1
            K = k - 1;
            break;
        }
        K = k;
    }

    // 重构柱子：无前驱的点是柱底，沿 matchL 走后继。DAG 无环 + 出入度<=1 => 恰为若干条链的划分。
    vector<vector<int> > cols;
    vector<char> seen(K + 2, 0);
    for (int v = 1; v <= K; ++v) {
        if (matchR[v] != -1) continue;
        vector<int> col;
        int u = v;
        while (u != -1) {
            if (seen[u]) { fprintf(stderr, "internal error: revisited %d\n", u); return 1; }
            seen[u] = 1;
            col.push_back(u);
            u = (u <= K ? matchL[u] : -1);
        }
        cols.push_back(col);
    }
    if ((int)cols.size() != n) {      // 理论上恰为 n（覆盖数每次至多 +1，故停在 K 时恰 = n）；不静默修补
        fprintf(stderr, "internal error: paths=%d, n=%d\n", (int)cols.size(), n);
        return 1;
    }
    for (int i = 1; i <= K; ++i) {
        if (!seen[i]) { fprintf(stderr, "internal error: %d uncovered\n", i); return 1; }
    }

    printf("%d\n", K);
    for (size_t i = 0; i < cols.size(); ++i) {
        for (size_t j = 0; j < cols[i].size(); ++j) {
            if (j) putchar(' ');
            printf("%d", cols[i][j]);
        }
        putchar('\n');
    }
    return 0;
}
