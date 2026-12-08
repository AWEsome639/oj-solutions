// UOJ #483. 【NOI2019】I 君的探险 —— 局部实现（仅子任务 1–5 的规模）
// 交互题（函数式）：实现 void explore(int N, int M)，不写 main。
// 未覆盖 #6–#25；未达满分线索见 uoj-483.md。默认编译即 #error，防止误当提交解。
#include "explore.h"

#include <cstdio>
#include <cstdlib>
#include <vector>

#ifndef A483_LOCAL
#error "uoj-483.cpp 只覆盖 N<=2000 的差分法（本地子任务 1-5），不是提交解；见 uoj-483.md。本地测试请加 -DA483_LOCAL。"
#endif

// 模型（由题面推出，不依赖交互库实现）：
//   记 m[x] 为“x 被 modify 过的次数 mod 2”，L[p] 为 p 的光态。
//   modify(x): L[x] ^= 1, L[p] ^= 1 (p~x)。因此 L[p] = XOR_{q in {p}∪N(p)} m[q]。
//   query(p) 读 L[p]。（grader.cpp 里 col/mod 两数组正是该式的两次刷新，等价。）
// 差分法：按 i=0..N-2 顺序各 modify(i) 恰好一次（不撤销），
//   第 i 步后 query(j)(j>i) 与第 i-1 步的值比较，差异 = [i∈闭邻域(j)] = [i~j]（j>i 时自身项无关）。
//   代价：N-1 次 modify + N(N-1)/2 次 query。
void explore(int N, int M) {
    (void)M;
    if (N > 2000) {  // 硬约束②：规模超出本实现能保证次数的范围就 abort()，不伪装可解
        std::fprintf(stderr, "a483: N=%d > 2000, unsupported (see uoj-483.md)\n", N);
        std::abort();
    }
    std::vector<char> last(N, 0);  // 初始全关；last[j] = 第 i-1 步后 j 的光态
    for (int i = 0; i + 1 < N; ++i) {
        modify(i);
        for (int j = i + 1; j < N; ++j) {
            int v = query(j);
            if (v != (int)last[j]) report(i, j);
            last[j] = (char)v;
        }
    }
}
