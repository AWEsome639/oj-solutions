// UOJ #410 【IOI2018】meetings —— 函数式题（meetings.h + grader.cpp，勿写 main）
//
// 模型（已用 O(len^2) 真值器逐 x 枚举验证，见 uoj-410.md ⑥）：
//   cost(L,R,x) = sum_{y=L..R} max(H[min(x,y) .. max(x,y)])
//   答案 = min_{x in [L,R]} cost(L,R,x)
//   等价分解：A_L(x)=sum_{y=L..x} max(H[y..x])，B_R(x)=sum_{y=x..R} max(H[x..y])，
//   cost = A_L(x) + B_R(x) - H[x]（x 处被算两次）。
//   每次询问用单调栈在 O(len) 内求出全部 A_L(x)、B_R(x)，再取最小。
//
// 复杂度：O(sum_j (R_j-L_j+1))。对 N,Q<=5000 的子任务绰绰有余（25M 次），
//   但满规模 N=Q=750000 时是 5.6e11 级，必然超时 —— 满分需
//   笛卡尔树 + 线段树（区间加 / 区间对一次函数取 min）+ 树上二分 O((N+Q)logN)。
//   ⇒ 本文件是「精确但不满分」的版本（约 19/100），不是提交解。
//
// 头文件：一次全带（历史 CE 教训：裸 greater<int> 缺 <functional>）。
#include <vector>
#include <algorithm>
#include <functional>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <utility>

// 供本地 grader.cpp 使用；线上若已提供 meetings.h 则签名必须完全一致。
#include "meetings.h"

std::vector<long long> minimum_costs(std::vector<int> H, std::vector<int> L,
                                     std::vector<int> R) {
  const int n = (int)H.size();
  const int Q = (int)L.size();
  std::vector<long long> C(Q);
  if (Q == 0) return C;

  // 复用的工作区（避免每次询问重新分配）
  std::vector<long long> A(n), B(n);
  std::vector<int> stkH, stkC;

  for (int j = 0; j < Q; ++j) {
    int l = L[j], r = R[j];
    long long best = LLONG_MAX;

    // 从左往右扫：A[x] = sum_{y=l..x} max(H[y..x])
    stkH.clear();
    stkC.clear();
    long long total = 0;
    for (int x = l; x <= r; ++x) {
      int h = H[x];
      int cnt = 1;
      while (!stkH.empty() && stkH.back() <= h) {
        total -= (long long)stkH.back() * stkC.back();
        cnt += stkC.back();
        stkH.pop_back();
        stkC.pop_back();
      }
      stkH.push_back(h);
      stkC.push_back(cnt);
      total += (long long)h * cnt;
      A[x] = total;
    }

    // 从右往左扫：B[x] = sum_{y=x..r} max(H[x..y])
    stkH.clear();
    stkC.clear();
    total = 0;
    for (int x = r; x >= l; --x) {
      int h = H[x];
      int cnt = 1;
      while (!stkH.empty() && stkH.back() <= h) {
        total -= (long long)stkH.back() * stkC.back();
        cnt += stkC.back();
        stkH.pop_back();
        stkC.pop_back();
      }
      stkH.push_back(h);
      stkC.push_back(cnt);
      total += (long long)h * cnt;
      B[x] = total;
    }

    for (int x = l; x <= r; ++x) {
      long long c = A[x] + B[x] - (long long)H[x];
      if (c < best) best = c;
    }
    C[j] = best;
  }
  return C;
}
