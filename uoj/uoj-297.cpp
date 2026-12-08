// UOJ #297 【CTSC2017】密钥
// 传统题：读入 k, seed, S，自行按官方 cipher.cpp 生成集合 P，输出三问答案。
//
// 记号：给每个位置 j 赋权 c_j = +1 (j in P) / -1 (否则)，Q_0=0, Q_j=Q_{j-1}+c_j，
// 圆周总权为 -1（k 个 +1，k+1 个 -1）。设 X 在 t，则从 X 顺时针走到 u 的路径和
//   u>t: Q_u - Q_t ;  u<t: Q_u - Q_t - 1 .
//
// 取 i = 最后一个使 Q_i 最大的下标（Q_0..Q_{n-1}），令 X0 = i+1，并把圆的起点转到 X0
// （旋转后位置 0 即 X0，且 X0 必非 P）。旋转后记层高 l_t，则 l_0=0、l_t<=0、l_{n-1}=0。
//   u>t: 路径和 = l_u - l_t ;  u<t: 路径和 = l_u - l_t - 1 .
//
// 第一、二问（P 是 A 的位置）：A 强 <=> 路径和 >= 1 =>
//   f_A(t) = #{A u>t: l_u > l_t} + #{A u<t: l_u > l_t+1}
//          = SA[l_t] - #{A u<t: l_u = l_t+1},  SA[l]=#{A: l > l} 的计数后缀。
// 第三问（P 是 B 的位置，A 是其余位置）：原路径和 = -(上面对 B=+1 的走法和)，A 强 <=> 走法和 <= -1 =>
//   f_B(t) = #{非P u>t: l_u < l_t} + #{非P u<t: l_u <= l_t}
//          = SB[l_t] + #{非P u<t: l_u = l_t}   (SB[l]=#{非P: l < l_t})。
// 两式都只依赖 l_t 与"t 之前的同层计数"，一遍扫描即可得到全部候选的 f 值。
// 层高取值范围 [-k,0]，用 id = 1-l 映射到 [1,k+1] 做数组下标。

#include <cstdio>
#include <cstdlib>

static const int MAXN = 20000005;
static unsigned char p[MAXN];

int main() {
    int k = 0, sd = 0, S = 0;
    if (std::scanf("%d", &k) != 1) return 0;
    if (std::scanf("%d", &sd) != 1) return 0;
    if (std::scanf("%d", &S) != 1) return 0;

    const int n = 2 * k + 1;

    // ---- 官方 cipher.cpp 的生成器，一字不改地照抄 ----
    {
        int seed = sd;
        int t = 0;
        for (int i = 1; i <= n; ++i) {
            seed = ((seed * 12321) ^ 9999) % 32768;
            p[i] = static_cast<unsigned char>((seed / 128) % 2);
            t += p[i];
        }
        int i = 1;
        while (t > k) { while (p[i] == 0) ++i; p[i] = 0; --t; }
        while (t < k) { while (p[i] == 1) ++i; p[i] = 1; ++t; }
    }

    const int sz = k + 3;
    int *sA = static_cast<int *>(std::calloc(static_cast<size_t>(sz), sizeof(int)));
    int *sN = static_cast<int *>(std::calloc(static_cast<size_t>(sz), sizeof(int)));
    int *cA = static_cast<int *>(std::calloc(static_cast<size_t>(sz), sizeof(int)));
    int *cN = static_cast<int *>(std::calloc(static_cast<size_t>(sz), sizeof(int)));
    if (!sA || !sN || !cA || !cN) return 0;

    // ---- 旋转点：最后一个达到 Q 最大值的下标 i，X0 = i+1 ----
    int X0 = 1;
    {
        int Q = 0, bestQ = 0, bestIdx = 0;
        for (int j = 1; j <= n - 1; ++j) {
            Q += p[j] ? 1 : -1;
            if (Q >= bestQ) { bestQ = Q; bestIdx = j; }
        }
        X0 = bestIdx + 1;
    }

    // ---- 第一遍：统计各层高的 A 个数 (sA) 与非 P 位置个数 (sN) ----
    sN[1]++;                      // 旋转后位置 0 即 X0，它是非 P，层高 0
    {
        int lvl = 0;
        for (int pos = X0 + 1; pos <= n; ++pos) {
            lvl += p[pos] ? 1 : -1;
            if (p[pos]) sA[1 - lvl]++; else sN[1 - lvl]++;
        }
        for (int pos = 1; pos < X0; ++pos) {
            lvl += p[pos] ? 1 : -1;
            if (p[pos]) sA[1 - lvl]++; else sN[1 - lvl]++;
        }
    }

    // sA[id] <- #{A : id' < id}（即层高严格大于当前层高的 A 数）
    {
        long long s = 0;
        for (int id = 0; id < sz; ++id) { int c = sA[id]; sA[id] = static_cast<int>(s); s += c; }
    }
    // sN[id] <- #{非P : id' > id}（即层高严格小于当前层高的非 P 数）
    {
        long long s = 0;
        for (int id = sz - 1; id >= 0; --id) { int c = sN[id]; sN[id] = static_cast<int>(s); s += c; }
    }

    // ---- 第二遍：沿旋转后的顺序扫描，逐个候选位置算三问的特征值 ----
    int ans1 = 0, ans2 = 0, ans3 = 0;
    {
        // 旋转后位置 0（原位置 X0）
        const int id0 = 1;
        int fA = sA[id0] - cA[id0 - 1];
        int fB = sN[id0] + cN[id0];
        if (fA == 0 && !ans1) ans1 = X0;
        if (fA == S && !ans2) ans2 = X0;
        if (fB == S && !ans3) ans3 = X0;
        cN[id0]++;                // X0 是非 P，进入"已扫过"的集合
    }
    {
        int lvl = 0;
        for (int pos = X0 + 1; pos <= n; ++pos) {
            lvl += p[pos] ? 1 : -1;
            const int id = 1 - lvl;
            if (p[pos]) {
                cA[id]++;
            } else {
                const int fA = sA[id] - cA[id - 1];
                const int fB = sN[id] + cN[id];
                if (fA == 0 && !ans1) ans1 = pos;
                if (fA == S && !ans2) ans2 = pos;
                if (fB == S && !ans3) ans3 = pos;
                cN[id]++;
            }
        }
        for (int pos = 1; pos < X0; ++pos) {
            lvl += p[pos] ? 1 : -1;
            const int id = 1 - lvl;
            if (p[pos]) {
                cA[id]++;
            } else {
                const int fA = sA[id] - cA[id - 1];
                const int fB = sN[id] + cN[id];
                if (fA == 0 && !ans1) ans1 = pos;
                if (fA == S && !ans2) ans2 = pos;
                if (fB == S && !ans3) ans3 = pos;
                cN[id]++;
            }
        }
    }

    std::printf("%d\n%d\n%d\n", ans1, ans2, ans3);
    std::free(sA); std::free(sN); std::free(cA); std::free(cN);
    return 0;
}
