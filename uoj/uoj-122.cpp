// UOJ #122 【NOI2013】树的计数
// 给定一棵有根树的 DFS 序(先序)与 BFS 序，求所有合法树的高度的平均值。
// 结论：合法树的“分层点”集合 = 必分层集合 F ∪ 任意子集 O（每个可选点独立，概率 1/2），
//       故 E[height] = 1 + |F| + |O|/2。
// F = {2} ∪ { i>=3 : posDFS[b_i] < posDFS[b_{i-1}] }
// O = 2..n 中既不在 F、也不被“含强制分层点的先序邻接区间 (q_j,q_{j+1}]”覆盖的点。
// O(n)。
#include <cstdio>
#include <vector>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> A(n + 1), B(n + 1), pos(n + 1);
    for (int i = 1; i <= n; ++i) {
        if (scanf("%d", &A[i]) != 1) return 0;
        pos[A[i]] = i;                 // 节点在 DFS 序中的位置
    }
    for (int i = 1; i <= n; ++i)
        if (scanf("%d", &B[i]) != 1) return 0;

    vector<int> c(n + 1);
    for (int i = 1; i <= n; ++i) c[i] = pos[B[i]];   // BFS 第 i 个点的 DFS 位置

    vector<char> forced(n + 1, 0);
    if (n >= 2) forced[2] = 1;                        // 根的孩子们必在第 2 层
    for (int i = 3; i <= n; ++i)
        if (c[i] < c[i - 1]) forced[i] = 1;           // 同层内 BFS 序必等于 DFS 序

    vector<int> pre(n + 1, 0);
    for (int i = 1; i <= n; ++i) pre[i] = pre[i - 1] + (forced[i] ? 1 : 0);

    vector<int> invB(n + 1);
    for (int i = 1; i <= n; ++i) invB[B[i]] = i;

    vector<int> diff(n + 3, 0);
    for (int j = 1; j + 1 <= n; ++j) {
        int a = invB[A[j]], b = invB[A[j + 1]];
        // 先序相邻两点：层差 = 区间 (a,b] 内的分层点数，必须 <= 1
        if (b > a && pre[b] - pre[a] > 0) {
            ++diff[a + 1];
            --diff[b + 1];
        }
    }

    long long forcedCnt = 0, freeCnt = 0;
    int cover = 0;
    for (int i = 2; i <= n; ++i) {
        cover += diff[i];
        if (forced[i]) ++forcedCnt;
        else if (cover == 0) ++freeCnt;
    }

    double ans = 1.0 + (double)forcedCnt + 0.5 * (double)freeCnt;
    printf("%.3f\n", ans);
    return 0;
}
