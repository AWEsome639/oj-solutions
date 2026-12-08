// UOJ #1034 【UR #33】黑暗幻想
//
// 结论：Bob（后手走的一方）只在 Alice 只能走一步时可能赢。
//   设 R = floor(n/k) 为 Alice 能走的步数。
//   - 若 R >= 2，Alice 每轮只删 Bob 当前位置的邻居（删“最有用”的那 k 个）即可保证 Bob 在 R 步内被憋死：
//     树上相邻两点 u,v 满足 N(u)∩N(v)=∅，于是 Alice 的这次删除不会影响 Bob 下一站的选项，
//     于是 Bob 的可存活步数 g 满足 g(v)=0 (deg(v)<=k)，否则 g(v)=1+ “邻居中 g 第 (k+1) 大的那个”
//     （Alice 删掉 k 个最有用的邻居，Bob 只能选剩下的里最好的）。要 g(t)>=R 需要
//     (k+1)^{R-1}*(k+2)+... <= n 量级的节点数，而 R=floor(n/k)>=2 时永远不够。
//   - 若 R == 1（即 2k > n）：Alice 删 k 个点后剩 n-k < k 个白点，Bob 只需走一步。
//     她能一次封死当且仅当 deg(t) <= k。故 Bob 赢 <=> deg(t) > k。
// 所以每个询问答案是 O(1)：'B' iff (2*k > n && deg[t] > k)。
#include <cstdio>
#include <vector>

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    std::vector<int> deg(n + 1, 0);
    for (int i = 1; i < n; ++i) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) return 0;
        ++deg[u];
        ++deg[v];
    }
    int q;
    if (scanf("%d", &q) != 1) return 0;
    std::vector<char> out;
    out.reserve((size_t)q * 2);
    for (int i = 0; i < q; ++i) {
        int t, k;
        if (scanf("%d %d", &t, &k) != 2) break;
        bool bobWin = (2LL * k > (long long)n) && (deg[t] > k);
        out.push_back(bobWin ? 'B' : 'A');
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
