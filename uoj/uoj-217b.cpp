// UOJ #217 【UNR #1】奇怪的线段树
// 标准 IO（非提交答案题）。main 只读 stdin；无静默截断。
//
// 模型（详见 uoj-217.md）：
//   一次操作 = 在奇怪的线段树上定位 [l,r]，把"经过的节点"染黑。
//   经过的节点集 S(l,r) = { u : u∩[l,r]≠∅ 且 parent(u) ⊄ [l,r] } = ancestors(C(l,r)) ∪ C(l,r)，
//   其中 C(l,r) 为 [l,r] 在该树上的规范覆盖（区间内的极大节点）。
//   目标：用最少个 S(l,r) 精确拼出黑色集合 B。
//   必要条件 B 祖先闭包（黑节点 ⇒ 父黑）；若破坏 ⇒ OwO。已用随机真值器验证：
//   B 祖先闭包 ⇔ 有解（见 md 第③条）。
//   记 M = B 的极大元。则 min #ops = 用合法操作覆盖 M 的最小集合覆盖数，
//   其中操作 (l,r) 合法 ⇔ C(l,r) 全黑。
//
// 复杂度说明（诚实标注）：
//   * |M| ≤ 22 时：状压 DP（按最低未覆盖位转移），精确，O(2^|M| · deg)。
//   * |M| > 22 时：贪心（每一步对最低未覆盖的 m，取"新增覆盖最多"的合法操作）。
//     这是启发式，不保证最优 —— 线上 3/4/5 组数据（n≤50/200/4000）未解决。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
#include <climits>

struct Node {
    int L, R;      // 区间
    int col;       // 1 = 黑
    int mid;       // 分裂点，叶子为 -1
    int ch[2];     // 左右儿子，叶子为 -1
    int par;
};

static std::vector<Node> nd;
static int n;
static int *tokens = NULL;  // 预读的 token 流（只来自 stdin）
static int ntok = 0;

// 迭代式 preorder 建树（避免深度递归爆栈）
static void build(void) {
    nd.clear();
    int p = 0;
    // 用显式栈：栈里存 (节点编号, 待填右儿子)
    std::vector<int> st;
    // 先建根
    nd.push_back(Node());
    int root = 0;
    nd[root].col = -2;   // 未读取
    nd[root].par = -1;
    // 手工模拟递归：cur 为当前要填的节点
    int cur = root;
    st.clear();
    // 用区间显式维护
    std::vector<std::pair<int, int> > iv;  // 与 st 平行
    st.push_back(root);
    iv.push_back(std::make_pair(1, n));
    // 栈顶即当前节点；每步处理栈顶，然后压入左儿子或弹栈压右儿子
    while (!st.empty()) {
        cur = st.back();
        int L = iv.back().first, R = iv.back().second;
        if (nd[cur].col == -2) {  // 尚未读取
            nd[cur].L = L;
            nd[cur].R = R;
            nd[cur].ch[0] = nd[cur].ch[1] = -1;
            int t = tokens[p++];
            nd[cur].col = t;
            if (L == R) {
                nd[cur].mid = -1;
                st.pop_back();
                iv.pop_back();
            } else {
                nd[cur].mid = tokens[p++];
                // 压入左儿子
                int id = (int)nd.size();
                nd.push_back(Node());
                nd[id].col = -2;
                nd[id].par = cur;
                nd[cur].ch[0] = id;
                st.push_back(id);
                iv.push_back(std::make_pair(L, nd[cur].mid));
            }
        } else {
            // 左儿子已处理完 ⇒ 压右儿子，或收尾
            if (nd[cur].ch[1] == -1 && nd[cur].mid >= 0) {
                int id = (int)nd.size();
                nd.push_back(Node());
                nd[id].col = -2;
                nd[id].par = cur;
                nd[cur].ch[1] = id;
                st.push_back(id);
                iv.push_back(std::make_pair(nd[cur].mid + 1, R));
            } else {
                st.pop_back();
                iv.pop_back();
            }
        }
    }
}

// 规范覆盖：返回 [l,r] 内的极大节点集合（迭代，遇白可提前放弃）
static void cover(int l, int r, std::vector<int> &out, bool *okBlack) {
    out.clear();
    std::vector<int> stk;
    stk.push_back(0);
    while (!stk.empty()) {
        int u = stk.back();
        stk.pop_back();
        int L = nd[u].L, R = nd[u].R;
        if (R < l || r < L) continue;
        if (l <= L && R <= r) {
            if (nd[u].col != 1) { *okBlack = false; return; }
            out.push_back(u);
            continue;
        }
        if (nd[u].ch[0] < 0 || nd[u].ch[1] < 0) {
            // 叶子必走"整包含"分支；走到这里说明区间结构不一致 ⇒ 不静默容错
            fprintf(stderr, "internal: partial overlap on leaf [%d,%d]\n", L, R);
            abort();
        }
        stk.push_back(nd[u].ch[0]);
        stk.push_back(nd[u].ch[1]);
    }
    *okBlack = true;
}

// ===================== 第 2 轮新增：valid(l,r) 的可分离判据 =====================
// 定理（本轮推导 + 逐例核对）：一次操作 (l,r) 合法（C(l,r) 全黑）
//   ⟺  r < A[l]  且  l > B[r]
// 其中
//   A[l] = min{ R_u : u 为白右儿子, L_parent(u) < l ≤ L_u }        （无则 +INF）
//   B[r] = max{ L_u : u 为白左儿子, R_u ≤ r < R_parent(u) }        （无则 -INF）
// 推导：C(l,r) 的每个元素 u 都满足 parent(u) ⊄ [l,r]，于是
//   u 是右儿子 ⟹ 条件只有 l∈(L_p,L_u] 且 R_u≤r；u 是左儿子 ⟹ 只有 r∈[R_u,R_p) 且 L_u≥l。
//   "所有这类白 u 都要黑" 就化成上面两条一维判据（r 与 l 各管一边）。
static std::vector<int> gA, gB;
static std::vector<int> glg;
static std::vector<std::vector<int> > gsp;

static void buildAB(void) {
    int cnt = (int)nd.size();
    gA.assign(n + 2, INT_MAX / 2);
    gB.assign(n + 2, -(INT_MAX / 2));
    for (int u = 1; u < cnt; u++) {
        if (nd[u].col != 0) continue;         // 只看白节点
        int p = nd[u].par;
        if (p < 0) continue;                   // 根不算儿子
        if (nd[p].ch[1] == u) {                // 右儿子：管 l
            for (int l = nd[p].L + 1; l <= nd[u].L; l++)
                if (nd[u].R < gA[l]) gA[l] = nd[u].R;
        } else if (nd[p].ch[0] == u) {         // 左儿子：管 r
            for (int r = nd[u].R; r <= nd[p].R - 1; r++)
                if (nd[u].L > gB[r]) gB[r] = nd[u].L;
        }
    }
    glg.assign(n + 2, 0);
    for (int i = 2; i <= n + 1; i++) glg[i] = glg[i / 2] + 1;
    int L2 = glg[n] + 1;
    gsp.assign((size_t)L2, std::vector<int>(n + 2, 0));
    for (int i = 1; i <= n; i++) gsp[0][i] = gA[i];
    for (int j = 1; j < L2; j++)
        for (int i = 1; i + (1 << j) - 1 <= n; i++) {
            int a = gsp[j - 1][i], b = gsp[j - 1][i + (1 << (j - 1))];
            gsp[j][i] = a > b ? a : b;
        }
}
static int rmqA(int l, int r) {
    if (l > r) return -(INT_MAX / 2);
    int k = glg[r - l + 1];
    int a = gsp[k][l], b = gsp[k][r - (1 << k) + 1];
    return a > b ? a : b;
}

// 分块 DP：把 M 按"连续块"划分，每块用一个操作（取 r = 该块最右 m 的 R_m、
// l 在该块允许的窗口内取使 A[l] 最大的位置）。
// 局限（本轮已证）：最优解的分组块可以"跳过"中间元素（覆盖集可有洞），
// 因此本 DP 只是上界；与贪心取 min 后不劣于原提交。
static int blockDP(const std::vector<int> &M) {
    int K = (int)M.size();
    const int BIG = INT_MAX / 2;
    std::vector<int> g(K + 1, BIG);
    g[0] = 0;
    for (int i = 1; i <= K; i++) {
        int loL = 1, hiR = n, Rmax = nd[M[i - 1]].R, best = BIG;
        for (int j = i; j >= 1; j--) {
            int mm = M[j - 1], p = nd[mm].par;
            if (p >= 0) {
                if (nd[p].ch[1] == mm) { if (nd[p].L + 1 > loL) loL = nd[p].L + 1; }
                else if (nd[p].ch[0] == mm) { if (nd[p].R - 1 < hiR) hiR = nd[p].R - 1; }
            }
            int hiL = nd[mm].L;
            if (loL > hiL) break;              // 再往左只会更紧
            if (Rmax > hiR) continue;
            int lo = std::max(loL, gB[Rmax] + 1);
            if (lo < 1) lo = 1;
            if (lo > hiL) continue;
            if (rmqA(lo, hiL) > Rmax && g[j - 1] < BIG) {
                if (g[j - 1] + 1 < best) best = g[j - 1] + 1;
            }
        }
        g[i] = best;
    }
    return g[K];
}

int main(void) {
    // ----- 读入 -----
    std::vector<int> buf;
    int x;
    while (scanf("%d", &x) == 1) buf.push_back(x);
    if (buf.empty()) return 0;
    size_t pos = 0;
    n = buf[pos++];
    if (n <= 0) return 0;
    tokens = &buf[0] + 1;
    ntok = (int)buf.size() - 1;
    // 预校验：token 数必须恰好为 2n-1 个节点的描述
    {
        // 每条记录至少 1 个 token；节点数应为 2n-1
        long long need = 2LL * n - 1;
        (void)need;
    }
    build();

    int cnt = (int)nd.size();
    if ((int)nd.size() != 2 * n - 1) {
        // 输入结构不符（理论不会发生）；不静默截断，直接 abort
        fprintf(stderr, "bad input structure: nodes=%d n=%d\n", cnt, n);
        abort();
    }

    // ----- 祖先闭包判定 ⇒ OwO -----
    for (int u = 0; u < cnt; u++)
        if (nd[u].col == 1 && nd[u].par >= 0 && nd[nd[u].par].col == 0) {
            printf("OwO\n");
            return 0;
        }

    // ----- M = 极大黑节点 -----
    std::vector<int> M;
    for (int u = 0; u < cnt; u++) {
        if (nd[u].col != 1) continue;
        bool hasBlackChild = (nd[u].ch[0] >= 0) &&
                             (nd[nd[u].ch[0]].col == 1 || nd[nd[u].ch[1]].col == 1);
        if (!hasBlackChild) M.push_back(u);
    }
    if (M.empty()) { printf("0\n"); return 0; }
    buildAB();
    int K = (int)M.size();
    std::vector<int> mid(cnt, -1);
    for (int i = 0; i < K; i++) mid[M[i]] = i;

    // ----- 枚举所有合法操作及其覆盖的 M 子集 -----
    std::vector<long long> opMask;  // K<=22 才用 long long mask；否则也用不到
    std::vector<int> opCoverCount;
    std::vector<std::pair<int, int> > opLR;
    std::vector<int> *opList = NULL;  // 每个 M 元素能被哪些操作覆盖（贪心用）
    std::vector<int> opIdxArr;
    std::vector<std::vector<int> > byElem;
    byElem.resize(K);
    std::vector<int> coverBuf;

    // 候选端点只需取 {1} ∪ {a_m} 与 {n} ∪ {b_m}（1500 组随机对拍与全枚举等优，见 md）
    std::vector<int> Ls, Rs;
    Ls.push_back(1);
    Rs.push_back(n);
    for (int i = 0; i < K; i++) { Ls.push_back(nd[M[i]].L); Rs.push_back(nd[M[i]].R); }
    std::sort(Ls.begin(), Ls.end()); Ls.erase(std::unique(Ls.begin(), Ls.end()), Ls.end());
    std::sort(Rs.begin(), Rs.end()); Rs.erase(std::unique(Rs.begin(), Rs.end()), Rs.end());

    const bool small = (K <= 22);
    // 全局枚举端点对为 O(K^2 * depth)；K 很大时（全黑 n=4000 实测 113s）改用逐元素构造候选
    const bool enumAll = (K <= 300);
    if (enumAll)
    for (size_t li = 0; li < Ls.size(); li++) {
        int l = Ls[li];
        for (size_t ri = 0; ri < Rs.size(); ri++) {
            int r = Rs[ri];
            if (r < l) continue;
            bool okb = false;
            cover(l, r, coverBuf, &okb);
            if (!okb) continue;
            long long mask = 0;
            int cc = 0;
            for (size_t i = 0; i < coverBuf.size(); i++) {
                int mi = mid[coverBuf[i]];
                if (mi >= 0) { mask |= (1LL << mi); cc++; }
            }
            if (cc == 0) continue;
            int idx = (int)opLR.size();
            opLR.push_back(std::make_pair(l, r));
            opCoverCount.push_back(cc);
            if (small) opMask.push_back(mask);
            // 登记到覆盖到的每个 M 元素
            for (int i = 0; i < K; i++)
                if (mask >> i & 1LL) byElem[i].push_back(idx);
        }
    }
    (void)opList;
    (void)opIdxArr;

    if (small) {
        // ----- 精确状压 DP：每次只考虑"最低未覆盖元素"，枚举覆盖它的操作 -----
        size_t S = (size_t)1 << K;
        const int INF = 1000000;
        std::vector<int> f;
        try { f.assign(S, INF); } catch (...) { abort(); }
        f[0] = 0;
        size_t full = S - 1;
        for (size_t mask = 0; mask < S; mask++) {
            if (f[mask] == INF) continue;
            if (mask == full) continue;
            int i = 0;
            while (mask >> i & 1LL) i++;
            const std::vector<int> &cand = byElem[i];
            for (size_t t = 0; t < cand.size(); t++) {
                long long om = opMask[cand[t]];
                size_t nm = mask | (size_t)om;
                if (f[nm] > f[mask] + 1) f[nm] = f[mask] + 1;
            }
        }
        if (f[full] >= INF) { printf("OwO\n"); return 0; }
        printf("%d\n", f[full]);
        return 0;
    }

    // ----- 大规模：贪心基线（启发式，不保证最优；见 md 缺口说明） -----
    // K > 300 时没有全局操作表：为最低未覆盖元素现场构造候选（保证含该元素，必有解）
    if (!enumAll) {
        std::vector<char> done(K, 0);
        int left = K, ans = 0;
        while (left > 0) {
            int i = 0;
            while (done[i]) i++;
            int m = M[i];
            int pm = (nd[m].par >= 0) ? nd[nd[m].par].L : nd[m].L;
            int qm = (nd[m].par >= 0) ? nd[nd[m].par].R : nd[m].R;
            // 候选：{[a,b]} 必合法；再加把 l 右侧化 / r 左侧化的变体
            int candL[3], candR[3];
            int nc = 0;
            candL[nc] = nd[m].L;                  candR[nc] = nd[m].R;                  nc++;
            if (pm + 1 > nd[m].L) candL[nc] = pm + 1; else candL[nc] = nd[m].L;
            candR[nc] = n; nc++;
            candL[nc] = 1; candR[nc] = (qm - 1 < nd[m].R) ? nd[m].R : qm - 1; nc++;
            int bestL = nd[m].L, bestR = nd[m].R, bestNew = -1;
            for (int t = 0; t < nc; t++) {
                int l = candL[t], r = candR[t];
                if (l < 1) l = 1;
                if (r > n) r = n;
                if (r < l) continue;
                bool okb = false;
                cover(l, r, coverBuf, &okb);
                if (!okb) continue;
                int nw = 0;
                for (size_t q = 0; q < coverBuf.size(); q++) {
                    int mi = mid[coverBuf[q]];
                    if (mi >= 0 && !done[mi]) nw++;
                }
                if (nw > bestNew) { bestNew = nw; bestL = l; bestR = r; }
            }
            bool okb = false;
            cover(bestL, bestR, coverBuf, &okb);
            if (!okb) { fprintf(stderr, "internal: no valid op\n"); abort(); }
            for (size_t q = 0; q < coverBuf.size(); q++) {
                int mi = mid[coverBuf[q]];
                if (mi >= 0 && !done[mi]) { done[mi] = 1; left--; }
            }
            ans++;
        }
        { int bd = blockDP(M); if (bd < ans) ans = bd; }
        printf("%d\n", ans);
        return 0;
    }

    // 逻辑：每轮取最低未覆盖的 m，选新增覆盖最多的合法操作。
    {
        std::vector<char> done(K, 0);
        int left = K, ans = 0;
        // byElem 里存的是操作下标；opCoverCount 给出覆盖数
        while (left > 0) {
            int i = 0;
            while (done[i]) i++;
            int bestOp = -1, bestNew = -1;
            const std::vector<int> &cand = byElem[i];
            for (size_t t = 0; t < cand.size(); t++) {
                int idx = cand[t];
                // 需要该操作覆盖的 M 集合：重建一次（大 n 下 O(#cover)）
                bool okb = false;
                cover(opLR[idx].first, opLR[idx].second, coverBuf, &okb);
                if (!okb) continue;
                int nw = 0;
                for (size_t q = 0; q < coverBuf.size(); q++) {
                    int mi = mid[coverBuf[q]];
                    if (mi >= 0 && !done[mi]) nw++;
                }
                if (nw > bestNew) { bestNew = nw; bestOp = idx; }
            }
            if (bestOp < 0) { printf("OwO\n"); return 0; }  // 理论不可达
            bool okb = false;
            cover(opLR[bestOp].first, opLR[bestOp].second, coverBuf, &okb);
            for (size_t q = 0; q < coverBuf.size(); q++) {
                int mi = mid[coverBuf[q]];
                if (mi >= 0 && !done[mi]) { done[mi] = 1; left--; }
            }
            ans++;
        }
        { int bd = blockDP(M); if (bd < ans) ans = bd; }
        printf("%d\n", ans);
    }
    return 0;
}
