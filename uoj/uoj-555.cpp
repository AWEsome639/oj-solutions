// UOJ #555 【APIO2020】粉刷墙壁
// 提交形态：函数式（评测库提供 main），本文件只实现 minimumInstructions。
//
// 路线（滑动窗口 + 计数）：
//   要求 (x,y) 覆盖 [y, y+M)，第 l 段由承包商 (x+l) mod M 粉刷。
//   令 t = (x - y) mod M，则条件化为：∀l, C[y+l] ∈ B[(t+l) mod M]。
//   对每个位置 i，定义 T_i = { (j - i) mod M : j ∈ S(C[i]) }，S(c)=喜欢颜色 c 的承包商集合。
//   则 good[y] ⇔ 存在 t 同时属于窗口内全部 T_i（i ∈ [y,y+M)）。
//   窗口滑动时把 T_y 撤出、T_{y+M} 加入，用 count[t] 与 freq[c]=#{t:count[t]=c} 维护，
//   good[y] ⇔ freq[M] > 0。总代价 O(N + Σ_i f(C[i]))，由 Σ f(k)^2 ≤ 4e5 得 Σ f ≤ 2e5、
//   Σ_i f(C[i]) ≤ N·sqrt(4e5) ≈ 6.4e7。
//   最后对 good 做最少窗口覆盖的贪心（每步取 ≤ 当前未覆盖点的最大合法起点）。
#include "paint.h"

#include <vector>

int minimumInstructions(int N, int M, int K, std::vector<int> C,
                        std::vector<int> A, std::vector<std::vector<int>> B) {
    (void)A;

    // CSR：颜色 c 对应的承包商列表 lst[start[c] .. start[c+1])
    std::vector<int> cnt(K, 0);
    for (int j = 0; j < M; ++j)
        for (int c : B[j]) ++cnt[c];
    std::vector<int> start(K + 1, 0);
    for (int k = 0; k < K; ++k) start[k + 1] = start[k] + cnt[k];
    std::vector<int> lst(start[K]);
    {
        std::vector<int> pos(start.begin(), start.begin() + K);
        for (int j = 0; j < M; ++j)
            for (int c : B[j]) lst[pos[c]++] = j;
    }

    std::vector<int> count(M, 0);   // count[t] = 窗口内 t ∈ T_i 的 i 个数
    std::vector<int> freq(M + 1, 0);  // freq[c] = #{t : count[t] == c}
    freq[0] = M;

    // 把位置 i 的 T_i 加入(sign=+1)或撤出(sign=-1)窗口
    auto upd = [&](int i, int sign) {
        int r = i % M;
        int c = C[i];
        for (int p = start[c]; p < start[c + 1]; ++p) {
            int t = lst[p] - r;
            if (t < 0) t += M;
            int v = count[t];
            --freq[v];
            ++freq[v + sign];
            count[t] = v + sign;
        }
    };

    for (int i = 0; i < M; ++i) upd(i, +1);

    const int lim = N - M;  // 合法起点最大值
    std::vector<char> good(lim + 1, 0);
    good[0] = (freq[M] > 0);
    for (int y = 0; y < lim; ++y) {
        upd(y, -1);
        upd(y + M, +1);
        good[y + 1] = (freq[M] > 0);
    }

    // 最少窗口覆盖：贪心，每轮取 ≤ 当前未覆盖位置的最大合法起点
    int p = 0, ans = 0, best = -1, scan = 0;
    while (p < N) {
        while (scan <= lim && scan <= p) {
            if (good[scan]) best = scan;
            ++scan;
        }
        if (best < 0) return -1;          // 没有任何窗口能覆盖 p
        if (best + M <= p) return -1;     // 最大合法起点也接不上
        ++ans;
        p = best + M;                     // 覆盖到 best+M-1
    }
    return ans;
}
