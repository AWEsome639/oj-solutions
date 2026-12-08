// LibreOJ #3011 「JOI 2019 Final」画展 (Exhibition)
// 做法：
//   1) 画按美观度 V 升序排序；画框按大小 C 升序排序。
//   2) 若最终展 k 幅，则所用画框必为最大的 k 个（第 j 小的画框 <= 任意其他 k 个画框中第 j 小的）。
//      于是“选 k 幅”等价于判定：把 V 升序的画序列与这 k 个画框升序配对，
//      每幅被选画的大小 <= 对应画框大小；画在序列中的相对次序（递增下标）即摆法。
//   3) 判定可行性用贪心：第 j 个画框取“当前下标之后第一个大小 <= C_j 的画”。
//      正确性（交换论证）：若存在可行解 i_1<...<i_k，贪心解 g_1<...<g_k 归纳满足 g_j <= i_j：
//      i_j > i_{j-1} >= g_{j-1} 且 S_{i_j} <= C_j，故 i_j 是第 j 步的合法候选，最小合法的 g_j 必 <= i_j。
//      于是贪心成功 <=> 可行。贪心失败即无解。
//   4) 答案关于 k 单调（k 幅可行则更少必可行：删掉最大画框那幅即可），二分 k。
// 复杂度：O((N+M) log(N+M) + (N+M) log min(N,M))。

#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;

    vector<long long> S(N), V(N);
    for (int i = 0; i < N; ++i) {
        if (scanf("%lld %lld", &S[i], &V[i]) != 2) return 0;
    }
    vector<long long> C(M);
    for (int j = 0; j < M; ++j) {
        if (scanf("%lld", &C[j]) != 1) return 0;
    }

    // 按 V 升序排画；V 相同时必须按 S 升序！
    // 理由：同 V 的画在摆法中占据连续画框，若小组内前大后小可交换（S_y<S_x<=c_a<=c_b），
    // 故任何合法方案都能重排成组内 S 升序；若组内反序（如 S=100 在 S=50 前），
    // 贪心会误判 {50,100} 配 {50,100} 不可行——所以这个次序不是任意选的。
    vector<int> ord(N);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int a, int b) {
        if (V[a] != V[b]) return V[a] < V[b];
        return S[a] < S[b];
    });
    vector<long long> s(N);
    for (int i = 0; i < N; ++i) s[i] = S[ord[i]];

    sort(C.begin(), C.end());

    auto feasible = [&](int k) -> bool {
        if (k == 0) return true;
        int p = 0;  // 画序列指针，只前进
        for (int j = M - k; j < M; ++j) {  // 最大的 k 个画框，升序
            while (p < N && s[p] > C[j]) ++p;
            if (p == N) return false;
            ++p;  // 第 p 幅画放入画框 j，指针后移
        }
        return true;
    };

    int lo = 0, hi = min(N, M);
    while (lo < hi) {
        int mid = lo + (hi - lo + 1) / 2;
        if (feasible(mid))
            lo = mid;
        else
            hi = mid - 1;
    }
    printf("%d\n", lo);
    return 0;
}
