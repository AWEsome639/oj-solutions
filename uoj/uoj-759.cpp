// UOJ #759 【IOI2022】无线电信号塔 (Radio Towers) -- 函数式通信题
// 只实现 init / max_towers，不含 main（grader 是 stub.cpp）。
//
// 关键结论（自证）：
//   设租借集合按编号排序 s_1<...<s_m。两塔 i<j 可通信
//     <=> 开区间 (i,j) 内最大高度 M(i,j) >= max(H[i],H[j]) + D.
//   引理：只需检查相邻两项。
//     证：对任意 a<c，令 X=max(H[s_a],H[s_c])，此时 X 必等于某一端点高度。
//         若 X=H[s_a]，则 s_a 与 s_{a+1} 之间的隔塔 k 满足 H[k]>=max(H[s_a],H[s_{a+1}])+D
//         >= H[s_a]+D = X+D，而 k 也在 (s_a,s_c) 内；X=H[s_c] 对称取 s_{c-1} 的隔塔。
//         （max 只由两端点决定，故"某一端点就是最大者"，隔塔必落在该端点内侧。）
//   => 答案是 DAG 上的最长链：dp[j] = 1 + max{ dp[i] : i<j 且 M(i,j) >= max(H[i],H[j])+D }。
// 本文件为朴素实现：每个询问 O(len^2)，正确但只够 Q=1,N<=2000（子任务 2）。
#include "towers.h"

#include <algorithm>
#include <vector>

namespace {
int N_;
std::vector<int> H_;
std::vector<int> dp_;
}  // namespace

void init(int N, std::vector<int> H) {
  N_ = N;
  H_ = H;
}

int max_towers(int L, int R, int D) {
  const long long Dll = D;
  dp_.assign(R + 1, 0);
  int best = 1;
  for (int j = L; j <= R; ++j) {
    int cur = 1;                 // 集合里只有 j 自己
    int mx = -1;                 // 开区间 (i,j) 的最大高度；-1 表示空区间（高度>=1）
    for (int i = j - 1; i >= L; --i) {
      if (mx >= 0) {             // 空开区间不能通信
        long long need = std::max(H_[i], H_[j]) + Dll;
        if (mx >= need && dp_[i] + 1 > cur) cur = dp_[i] + 1;
      }
      if (H_[i] > mx) mx = H_[i];
    }
    dp_[j] = cur;
    if (cur > best) best = cur;
  }
  return best;
}
