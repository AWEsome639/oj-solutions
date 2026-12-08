// UOJ #408 【IOI2018】机械娃娃 (doll)
// 函数式题：只实现 create_circuit，禁止写 main。
//
// 构造思路（分组计数器树）：
//   记每个触发器 i 在 A 中出现 cnt[i] 次。把触发器分组；同组的触发器共用同一棵
//   “下降计数器树”的根（即 C[i] 全部指向该组树根）。
//   * 树是满二叉树，叶数 P = 2^m（P >= 组内事件总数 c），开关数 P-1。
//   * 叶子按“计数器序”= 堆序从左到右被访问（根每进一次算一次下降，逐层减半）。
//   * 组内事件（每次出现之后要进入的下一个触发器/出口）按全局出现顺序，
//     依次挂在叶子 0..c-2 与最后一个叶子 P-1 上；中间 (P-c) 个叶子回指树根（空转）。
//   这样树根的进入次数 = c + (P-c) = P 为偶数，其余结点进入 2^{m-d} 次也为偶数，
//   结束时所有开关状态必为 X；且第 c 个事件落在最后一个叶子上，发完即离树。
//
// 复杂度：S = sum(P_g - 1) <= 2N，P_inv <= 18 * 2N <= 7.2e6 <= 2e7。
#include <vector>
#include <algorithm>
#include <cstdint>

#include "doll.h"

namespace {

// 下次进入的事件：位置 pos 的事件发完后要进入的器件（出口 = 0）
int nextOf(const std::vector<int> &A, int N, int pos) {
  return (pos + 1 < N) ? A[pos + 1] : 0;
}

// 位反转（位数 d）
int bitrev(int x, int d) {
  int r = 0;
  for (int i = 0; i < d; ++i) r |= ((x >> i) & 1) << (d - 1 - i);
  return r;
}

}  // namespace

void create_circuit(int M, std::vector<int> A) {
  const int N = (int)A.size();

  std::vector<int> C((size_t)M + 1, 0);
  std::vector<int> X, Y;

  if (N <= 0) {
    answer(C, X, Y);
    return;
  }

  // 每个触发器的出现位置
  std::vector<std::vector<int>> occ((size_t)M + 1);
  for (int j = 0; j < N; ++j) occ[A[j]].push_back(j);

  // 分组：按出现次数从大到小，每组挑 k 使 (P-1)/sum 最小（P = 2^ceil(log2 sum)）
  std::vector<int> order;
  for (int i = 1; i <= M; ++i)
    if (!occ[i].empty()) order.push_back(i);
  std::sort(order.begin(), order.end(),
            [&](int a, int b) { return occ[a].size() > occ[b].size(); });

  std::vector<std::vector<int>> groups;
  for (size_t i = 0; i < order.size();) {
    double bestR = 1e18;
    int bestK = 1;
    long long sum = 0;
    for (int k = 1; k <= 64 && i + (size_t)k <= order.size(); ++k) {
      sum += (long long)occ[order[i + k - 1]].size();
      if (sum > (1LL << 18)) break;
      int P = 1;
      while (P < sum) P <<= 1;
      double r = (double)(P - 1) / (double)sum;
      if (r < bestR - 1e-12) {
        bestR = r;
        bestK = k;
      }
    }
    std::vector<int> g;
    for (int k = 0; k < bestK; ++k) g.push_back(order[i + k]);
    i += (size_t)bestK;
    groups.push_back(g);
  }

  C[0] = A[0];  // 起点直连第一个触发器

  for (const std::vector<int> &g : groups) {
    // 组内事件按全局位置排序
    std::vector<int> pos;
    for (int t : g)
      for (int p : occ[t]) pos.push_back(p);
    std::sort(pos.begin(), pos.end());
    const int c = (int)pos.size();

    int P = 1, m = 0;
    while (P < c) {
      P <<= 1;
      ++m;
    }

    if (P == 1) {  // 单次出现：无需开关，直接指过去
      int t = g[0];
      C[t] = nextOf(A, N, pos[0]);
      continue;
    }

    const int base = (int)X.size();  // 本组开关在全局的起始下标（0 基）
    X.resize((size_t)base + P - 1);
    Y.resize((size_t)base + P - 1);

    // 第 j 次下降（计数器序）到达的叶子：堆序叶偏移 = bitrev(j, m)
    std::vector<int> tgtAtLeaf((size_t)P, 0);
    for (int j = 0; j < P; ++j) {
      int tgt;
      if (j < c - 1) {
        tgt = nextOf(A, N, pos[j]);
      } else if (j == P - 1) {
        tgt = nextOf(A, N, pos[c - 1]);
      } else {
        tgt = -(base + 1);  // 空转：回到本组树根
      }
      tgtAtLeaf[bitrev(j, m)] = tgt;
    }

    // 堆序建满二叉树：结点 1..P-1 是开关，>=P 是叶子槽
    for (int t = 1; t <= P - 1; ++t) {
      int l = 2 * t, r = 2 * t + 1;
      X[base + t - 1] = (l < P) ? -(base + l) : tgtAtLeaf[l - P];
      Y[base + t - 1] = (r < P) ? -(base + r) : tgtAtLeaf[r - P];
    }
    for (int t : g) C[t] = -(base + 1);
  }

  answer(C, X, Y);
}
