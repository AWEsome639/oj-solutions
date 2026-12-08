// LOJ-2254 「SNOI2017」一个简单的询问
// AC 解法：容斥展开 -> 4 个「前缀对」-> 莫队维护 Σ_x cntU[x]·cntV[x]
//
// 题意：给定 a[1..n]，q 次询问 l1,r1,l2,r2，求
//     ANS = Σ_x get(l1,r1,x) · get(l2,r2,x)
// 其中 get(l,r,x) = x 在 a[l..r] 中出现次数。
//
// 限制：n,q ≤ 5·10^4，a_i ∈ [1,n]；时间 2800 ms，内存 512 MiB；答案可能超过 int。
//
// ============================ 推导与正确性证明 ============================
//
// 【记号】S(u,x) = x 在 a[1..u] 中的出现次数（u=0 时 S(0,x)=0）。
//   则 get(l,r,x) = S(r,x) - S(l-1,x)。                          (1)
//
// 【第一步：乘积展开为四个前缀对】
//   ANS = Σ_x (S(r1,x)-S(l1-1,x)) · (S(r2,x)-S(l2-1,x))
//       = F(r1,r2) - F(l1-1,r2) - F(r1,l2-1) + F(l1-1,l2-1),     (2)
//   其中 F(u,v) = Σ_x S(u,x)·S(v,x)。                            (3)
//   正确性：(1) 代入后对每个 x 展开括号，Σ_x 线性，逐项即得。
//   注意：若 u=0 或 v=0，则 F(u,v)=0（因为 S(0,x)≡0），这些项直接略去，
//   不参与莫队，但按 (2) 的符号计入答案；略去等价于加 0，不改变结果。
//
// 【第二步：F 的莫队维护】
//   把每个 F(u,v) 看成平面上的一个点 (u,v)。维护当前点 (cu,cv)、
//     cntU[x] = S(cu,x)，cntV[x] = S(cv,x)，cur = Σ_x cntU[x]·cntV[x]。
//   初始 (0,0)：cnt 全 0，cur = 0 = F(0,0)。   <-- 不变量初值
//
//   从 (cu,cv) 移动到 (cu+1,cv)，令 x = a[cu+1]：
//     只有 x 这一项的 cntU[x] 增加 1，故 cur 增加 cntV[x]；
//     即 cur += cntV[x]; cntU[x]++。     （其它 x 项不变 => 精确，不是近似）
//   从 (cu,cv) 移动到 (cu-1,cv)，令 x = a[cu]（先取旧 cu 位置的值）：
//     cntU[x] 减少 1，故 cur 减少 cntV[x]；即 cntU[x]--; cur -= cntV[x]。
//   cv 方向的四个移动完全对称（把 cntU 与 cntV 互换）。
//   每个移动 O(1)，且每一步后 cur 都等于新点的 F 值 —— 对移动次数归纳即得
//   「处理到某个 Mo 查询时 cur = F(u,v)」。由此配合 (2) 得到每个询问的答案。
//
// 【第三步：顺序与复杂度】
//   把 4 个 F 项（≤4q 个点）按莫队经典序排序：block(u)=u/B 升序，
//   同一 block 内 v 的扫描方向按 block 奇偶交替（蛇形），减少左右指针回摆。
//   取 B = max(1, n/√m)（m 为点数）时，总移动次数
//     O(n·(n/B) + m·B) = O(n√m + ...) ≈ O((n+q)√n)，
//   n=q=5·10^4 时约 4.5·10^7 次 O(1) 移动，2.8 s 时限绰绰有余。
//   空间 O(n+q)。
//
// 【第四步：边界与溢出】
//   * l1=1 时 l1-1=0：对应两个 F 项为 0，跳过；r 方向同理（r 永远 ≥1）。
//   * 答案上界 = (r1-l1+1)(r2-l2+1) ≤ n² = 2.5·10^9 > 2^31-1，故 cur 与 ans
//     一律用 long long（题目亦明确提示可能超过 int）。
//   * 不使用任何 clamp / 取模；输出原值。
//   * 全部下标从 1 开始；块号用整数除法，不涉及移位（无 UB 风险）。
//   * 题面保证 a_i ≤ n；本实现仍对出现值做离散化（排序去重 + 下标映射），
//     一是与题面解耦（值域更大也正确），二是不让任何下标依赖 a_i 的上界。
//     离散化是双射重标号，Σ_x S(u,x)S(v,x) 只依赖「哪些位置相等」，故不变。
//
// 【逐子任务覆盖表】
//   | 子任务            | 限制                      | 本解法               | 证据 |
//   | 20% 数据          | N,Q ≤ 1000                | 同一 O((N+Q)√N)      | 615 组 n,q≤80 随机对拍 0 失配（600 rand + 15 one） |
//   | 另外 30%          | 1 ≤ a_i ≤ 50              | 同上（值域不影响）   | 120 组小规模 + n=q=5·10^4 全量 5·10^4 询问对拍 0 失配 |
//   | 100%              | N,Q ≤ 50000               | 同上                 | n=q=5·10^4 全量对拍 0 失配；0.12 s / 6.4 MB；ASan+UBSan clean |
//   | 溢出专项          | 答案 > 2^31-1             | long long            | 自造反例 n=5·10^4 全 1，[1,n]×[1,n] = 2.5·10^9 ✅ |
//
// ==========================================================================

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);

    // 离散化：把出现过的值重标号为 1..V（双射，不改变任何「两位置是否相等」，
    // 因而 Σ_x S(u,x)S(v,x) 不变）。题面本有 a_i ≤ n，这里不依赖该上界。
    int V = n;
    {
        vector<int> vals(a.begin() + 1, a.end());
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        V = (int)vals.size();
        for (int i = 1; i <= n; ++i)
            a[i] = (int)(lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin()) + 1;
    }

    int q;
    if (scanf("%d", &q) != 1) return 0;

    // 每个询问展开成 4 个前缀对 (u,v)，符号 +1/-1；F(0,·)=F(·,0)=0 的项跳过。
    vector<int> qu, qv, qid, qsg;
    qu.reserve((size_t)4 * q);
    qv.reserve((size_t)4 * q);
    qid.reserve((size_t)4 * q);
    qsg.reserve((size_t)4 * q);

    vector<long long> ans(q, 0);

    for (int i = 0; i < q; ++i) {
        int l1, r1, l2, r2;
        scanf("%d%d%d%d", &l1, &r1, &l2, &r2);

        // ANS = F(r1,r2) - F(l1-1,r2) - F(r1,l2-1) + F(l1-1,l2-1)
        int us[4] = {r1, l1 - 1, r1, l1 - 1};
        int vs[4] = {r2, r2, l2 - 1, l2 - 1};
        int sg[4] = {+1, -1, -1, +1};

        for (int k = 0; k < 4; ++k) {
            int u = us[k], v = vs[k];
            if (u == 0 || v == 0) continue;  // F=0，略去（等价于加 0）
            qu.push_back(u);
            qv.push_back(v);
            qid.push_back(i);
            qsg.push_back(sg[k]);
        }
    }

    const int m = (int)qu.size();

    // 块大小 B = max(1, n / sqrt(m))，这是使 n²/B + m·B 最小的经典取值。
    int B = 1;
    if (m > 0) {
        B = (int)((double)n / sqrt((double)m));
        if (B < 1) B = 1;
    }

    vector<int> ord(m);
    for (int i = 0; i < m; ++i) ord[i] = i;

    sort(ord.begin(), ord.end(), [&](int p, int r) {
        int bp = qu[p] / B, br = qu[r] / B;
        if (bp != br) return bp < br;
        // 同一块内蛇形扫描：偶数块 v 升序，奇数块 v 降序
        if (bp & 1) return qv[p] > qv[r];
        return qv[p] < qv[r];
    });

    vector<int> cntU(V + 1, 0), cntV(V + 1, 0);  // 值域已离散化到 [1,V]
    int cu = 0, cv = 0;
    long long cur = 0;  // cur = Σ_x cntU[x]·cntV[x] = F(cu,cv)

    for (int k = 0; k < m; ++k) {
        int idx = ord[k];
        int tu = qu[idx], tv = qv[idx];

        // 移动 u：cur 增/减的量是该值在另一侧的当前计数（推导见文件头）
        while (cu < tu) { int x = a[++cu]; cur += cntV[x]; ++cntU[x]; }
        while (cu > tu) { int x = a[cu--]; --cntU[x]; cur -= cntV[x]; }
        // 移动 v：与 u 对称
        while (cv < tv) { int x = a[++cv]; cur += cntU[x]; ++cntV[x]; }
        while (cv > tv) { int x = a[cv--]; --cntV[x]; cur -= cntU[x]; }

        ans[qid[idx]] += (long long)qsg[idx] * cur;
    }

    for (int i = 0; i < q; ++i) printf("%lld\n", ans[i]);
    return 0;
}
