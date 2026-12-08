// UOJ #210 【UER #6】寻找罪犯
// 标准 IO（附件仅 ex_crime*.in/.ans，无 .h + grader.cpp）=> 必须有 main
//
// 建模：变量 c[y] = (y 是犯人)。供词 (x,y,t) 的真值字面量 s：
//   t=0 : s =  c[y]      （"y 是犯人"）
//   t=1 : s = !c[y]      （"y 不是犯人"）
// 题面条件  <=>  对每个嫌疑人 x 的所有供词：
//   (1) 每条 s_i 为真 或 x 是犯人：  (s_i v c_x)
//       —— 蕴含 x 非犯人 => 全部为真
//   (2) 至多一条为假 <=> 任意两条至少一条真：at-most-one(f_i = !s_i)
//       —— 蕴含 x 是犯人 => 假供词 <= 1
// 故为 2-SAT；"至多一条假"用前缀 OR 顺序编码（aux 变量），把 O(k^2) 条边降成 O(k)。
//
// 变量编号（0-based 布尔变量 v，结点 id = 2v + b，b=0 假 / 1 真）：
//   v = 0..n-1        : c[v]
//   v = n..            : 前缀 OR 辅助变量
// 约束边数 O(n+m)，Kosaraju 迭代版，O(n+m)。

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstddef>
#include <cstdint>
#include <vector>
#include <algorithm>

using std::vector;

static int nvar = 0;                 // 布尔变量个数
static vector<int> head, nxt, to;    // 原图（隐含图）
static vector<int> rhead, rnxt, rto; // 反向图

static inline int node_id(int v, int b) { return 2 * v + b; }
static inline int neg(int u) { return u ^ 1; }

static inline void add_edge(int u, int v) {
    to.push_back(v);
    nxt.push_back(head[u]);
    head[u] = (int)to.size() - 1;
    rto.push_back(u);
    rnxt.push_back(rhead[v]);
    rhead[v] = (int)rto.size() - 1;
}

// 子句 (a v b)，a/b 为字面量结点 id
static inline void add_clause(int a, int b) {
    add_edge(neg(a), b);
    add_edge(neg(b), a);
}

static void reserve_nodes(int n) { nvar = n; }

static void finalize_graph() {
    int N = 2 * nvar;
    head.assign(N, -1);
    rhead.assign(N, -1);
}

int main() {
    int n = 0, m = 0;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    // 第一遍：读入并按 x 分组，只存每条供词的真值字面量结点 id
    // 字面量 id 需要 n 已知，故先收集原始三元组
    vector<int> sx((size_t)m), sy((size_t)m), st((size_t)m);
    for (int i = 0; i < m; i++) {
        if (scanf("%d %d %d", &sx[(size_t)i], &sy[(size_t)i], &st[(size_t)i]) != 3) return 0;
        // 数据保证检查（题面：1<=x,y<=n, t in {0,1}）
        if (sx[(size_t)i] < 1 || sx[(size_t)i] > n) return 0;
        if (sy[(size_t)i] < 1 || sy[(size_t)i] > n) return 0;
        if (st[(size_t)i] != 0 && st[(size_t)i] != 1) return 0;
    }

    reserve_nodes(n);

    // 分组：x -> 该人的供词真值字面量列表
    vector<int> cnt((size_t)n + 1, 0);
    for (int i = 0; i < m; i++) cnt[(size_t)sx[(size_t)i]]++;
    vector<int> start((size_t)n + 2, 0);
    for (int x = 1; x <= n; x++) start[(size_t)x + 1] = start[(size_t)x] + cnt[(size_t)x];
    vector<int> fillp(start);
    vector<int> lit((size_t)m);
    for (int i = 0; i < m; i++) {
        int x = sx[(size_t)i], y = sy[(size_t)i], t = st[(size_t)i];
        int s = node_id(y - 1, t == 0 ? 1 : 0); // 供词真值字面量
        lit[(size_t)fillp[(size_t)x]++] = s;
    }
    sx.clear(); sx.shrink_to_fit();
    sy.clear(); sy.shrink_to_fit();
    st.clear(); st.shrink_to_fit();

    // 统计所需辅助变量（前缀 OR）：某人 k 条供词需 max(0, k-2) 个
    long long aux_need = 0;
    for (int x = 1; x <= n; x++) {
        int k = start[(size_t)x + 1] - start[(size_t)x];
        if (k >= 2) aux_need += (long long)(k - 2);
    }
    (void)aux_need;

    // 先算总变量数：n + sum(k-2)
    nvar = n + (int)aux_need;
    finalize_graph();

    // 建点/边
    int aux_used = 0; // 全局已用辅助变量个数（必须全局递增，否则不同人会撞同一变量）

    for (int x = 1; x <= n; x++) {
        int lo = start[(size_t)x], hi = start[(size_t)x + 1];
        int k = hi - lo;
        int cx = node_id(x - 1, 1); // "x 是犯人"
        for (int p = lo; p < hi; p++) {
            int s = lit[(size_t)p];
            add_clause(s, cx); // (s v c_x)
        }
        if (k >= 2) {
            // f_i = !lit[i]；P_1 = f_1；P_2..P_{k-1} 为辅助变量
            int fprev; // P_{i-1} 的结点 id（表示 "前 i-1 条里有假"）
            fprev = neg(lit[(size_t)lo]); // P_1 = f_1
            for (int i = 2; i <= k - 1; i++) {
                int fi = neg(lit[(size_t)(lo + i - 1)]);
                int P = node_id(n + aux_used, 1);
                aux_used++;
                // f_i => P_i
                add_clause(neg(fi), P);
                // P_{i-1} => P_i
                add_clause(neg(fprev), P);
                // f_i => !P_{i-1}
                add_clause(neg(fi), neg(fprev));
                fprev = P;
            }
            // 最后一条：f_k => !P_{k-1}
            int fk = neg(lit[(size_t)(hi - 1)]);
            add_clause(neg(fk), neg(fprev));
        }
    }

    int N = 2 * nvar;

    // ---------- Kosaraju（全迭代，避免爆栈）----------
    vector<int> order;
    order.reserve((size_t)N);
    vector<char> vis((size_t)N, 0);
    vector<int> stk;
    stk.reserve((size_t)N);
    vector<int> it;
    it.reserve((size_t)N);

    for (int s = 0; s < N; s++) {
        if (vis[(size_t)s]) continue;
        stk.clear();
        it.clear();
        vis[(size_t)s] = 1;
        stk.push_back(s);
        it.push_back(head[(size_t)s]);
        while (!stk.empty()) {
            int u = stk.back();
            int e = it.back();
            if (e != -1) {
                int v = to[(size_t)e];
                it.back() = nxt[(size_t)e];
                if (!vis[(size_t)v]) {
                    vis[(size_t)v] = 1;
                    stk.push_back(v);
                    it.push_back(head[(size_t)v]);
                }
            } else {
                order.push_back(u);
                stk.pop_back();
                it.pop_back();
            }
        }
    }

    vector<int> comp((size_t)N, -1);
    int cc = 0;
    for (int idx = N - 1; idx >= 0; idx--) {
        int s = order[(size_t)idx];
        if (comp[(size_t)s] != -1) continue;
        comp[(size_t)s] = cc;
        stk.clear();
        stk.push_back(s);
        while (!stk.empty()) {
            int u = stk.back();
            stk.pop_back();
            for (int e = rhead[(size_t)u]; e != -1; e = rnxt[(size_t)e]) {
                int v = rto[(size_t)e];
                if (comp[(size_t)v] == -1) {
                    comp[(size_t)v] = cc;
                    stk.push_back(v);
                }
            }
        }
        cc++;
    }

    // 矛盾判据
    for (int v = 0; v < nvar; v++) {
        if (comp[(size_t)node_id(v, 0)] == comp[(size_t)node_id(v, 1)]) {
            printf("Impossible\n");
            return 0;
        }
    }

    // Kosaraju 第二遍按结束时间逆序 => comp 号为拓扑序（源点在前）
    // 取真值使所选字面量的 SCC 更靠后（拓扑序更大）
    vector<int> ans;
    ans.reserve((size_t)n);
    for (int v = 0; v < n; v++) {
        int cf = comp[(size_t)node_id(v, 0)];
        int ct = comp[(size_t)node_id(v, 1)];
        if (ct > cf) ans.push_back(v + 1);
    }

    printf("%d\n", (int)ans.size());
    for (size_t i = 0; i < ans.size(); i++) {
        printf("%d%c", ans[i], i + 1 == ans.size() ? '\n' : ' ');
    }
    if (ans.empty()) printf("\n");
    return 0;
}
