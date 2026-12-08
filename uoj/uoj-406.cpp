// UOJ #406 【IOI2018】排座位  (functional: give_initial_chart / swap_seats, no main)
//
// 模型（从题面独立重推）
//   P_k = 参赛者 0..k-1 的座位集合；area_k = |bbox(P_k)|。
//   题面：长方形 S 美妙 <=> S 恰为 bbox 且 |S|=|bbox|=k。而 {belongs to P_k 的格子} 恒 ⊆ bbox(P_k)。
//   故 area_k == k  <=>  P_k 恰等于 bbox(P_k) <=> P_k 是美妙长方形。且恒有 area_k >= k。
//   答案 = #{ k : area_k == k }。
//   交换 a<b 只影响 k ∈ [a+1,b]：k<=a 前缀不含 a、b；k>b 前缀同时含 a、b，集合不变。
//   区间内 P'_k = P_k - {seat(a)} + {seat(b)}。
//   快跳：若 x 严格在旧 bbox 内部（且 y 在旧 bbox 内），则 bbox(P_k - x + y) = bbox(P_k) 不变
//        —— 这是集合层面的事实，与增量状态无关，故可整块跳过。
#include "seats.h"
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>

namespace {
int H_, W_, N_;
std::vector<int> pr, pc;               // participant -> row / col
std::vector<int> bR0, bR1, bC0, bC1;   // prefix bbox, index 1..N
std::vector<int> bArea;                // |bbox(P_k)|
int zeros = 0;
long long work = 0;                    // per-element updates actually done (counter, no truncation)
bool dbg = false, noskip = false;

const int SH = 9;                      // block 512
const int BS = 1 << SH;
int nb = 0;
std::vector<int> mxR0, mnR1, mxC0, mnC1;  // per block: max rmin, min rmax, max cmin, min cmax

inline void die(const char* m) { std::fprintf(stderr, "FATAL(seats): %s\n", m); std::abort(); }

void buildBlock(int b) {
  int L = b * BS + 1, R = std::min(N_, (b + 1) * BS);
  int a0 = bR0[L], a1 = bR1[L], a2 = bC0[L], a3 = bC1[L];
  for (int k = L + 1; k <= R; ++k) {
    if (bR0[k] > a0) a0 = bR0[k];
    if (bR1[k] < a1) a1 = bR1[k];
    if (bC0[k] > a2) a2 = bC0[k];
    if (bC1[k] < a3) a3 = bC1[k];
  }
  mxR0[b] = a0; mnR1[b] = a1; mxC0[b] = a2; mnC1[b] = a3;
}
}  // namespace

void give_initial_chart(int H, int W, std::vector<int> R, std::vector<int> C) {
  H_ = H; W_ = W;
  if (H_ <= 0 || W_ <= 0) die("bad H/W");
  long long n = (long long)H_ * W_;
  if (n > 1000000LL) die("HW > 1e6 (statement limit)");
  if ((int)R.size() != (int)n || (int)C.size() != (int)n) die("R/C size != HW");
  N_ = (int)n;
  dbg = (std::getenv("SEATS_DEBUG") != nullptr);
  noskip = (std::getenv("SEATS_NOSKIP") != nullptr);
  pr.assign(N_ + 1, 0); pc.assign(N_ + 1, 0);
  std::vector<char> seen((size_t)N_, 0);
  for (int i = 0; i < N_; ++i) {
    if (R[i] < 0 || R[i] >= H_ || C[i] < 0 || C[i] >= W_) die("R/C out of range");
    int key = R[i] * W_ + C[i];
    if (seen[(size_t)key]) die("duplicate seat");
    seen[(size_t)key] = 1;
    pr[i] = R[i]; pc[i] = C[i];
  }
  bR0.assign(N_ + 1, 0); bR1.assign(N_ + 1, 0);
  bC0.assign(N_ + 1, 0); bC1.assign(N_ + 1, 0);
  bArea.assign(N_ + 1, 0);
  zeros = 0;
  int rmin = 0, rmax = 0, cmin = 0, cmax = 0;
  for (int k = 1; k <= N_; ++k) {
    int i = k - 1;
    if (k == 1) { rmin = rmax = pr[i]; cmin = cmax = pc[i]; }
    else {
      if (pr[i] < rmin) rmin = pr[i];
      if (pr[i] > rmax) rmax = pr[i];
      if (pc[i] < cmin) cmin = pc[i];
      if (pc[i] > cmax) cmax = pc[i];
    }
    bR0[k] = rmin; bR1[k] = rmax; bC0[k] = cmin; bC1[k] = cmax;
    long long a = (long long)(rmax - rmin + 1) * (cmax - cmin + 1);
    if (a > (long long)N_) die("area > HW");
    bArea[k] = (int)a;
    work++;
    if (a == k) ++zeros;
  }
  nb = (N_ + BS - 1) / BS;
  mxR0.assign(nb, 0); mnR1.assign(nb, 0); mxC0.assign(nb, 0); mnC1.assign(nb, 0);
  for (int b = 0; b < nb; ++b) buildBlock(b);
  if (dbg) std::fprintf(stderr, "[seats] N=%d zeros=%d blocks=%d\n", N_, zeros, nb);
}

int swap_seats(int a, int b) {
  if (a < 0 || a >= N_ || b < 0 || b >= N_ || a == b) die("bad swap_seats args");
  if (a > b) std::swap(a, b);
  const int rx = pr[a], cx = pc[a];   // x: cell leaving the prefixes in [a+1,b]
  const int ry = pr[b], cy = pc[b];   // y: cell entering them
  // cur = bbox(P'_k) as k advances; start at k=a+1: bbox(P_a) ∪ {y}
  int rmin, rmax, cmin, cmax;
  if (a == 0) { rmin = rmax = ry; cmin = cmax = cy; }
  else {
    rmin = bR0[a]; rmax = bR1[a]; cmin = bC0[a]; cmax = bC1[a];
    if (ry < rmin) rmin = ry;
    if (ry > rmax) rmax = ry;
    if (cy < cmin) cmin = cy;
    if (cy > cmax) cmax = cy;
  }
  int k = a + 1;
  int dirtyLo = nb, dirtyHi = -1;
  while (k <= b) {
    int blk = (k - 1) >> SH;
    int L = blk * BS + 1, R = std::min(N_, (blk + 1) * BS);
    if (!noskip && L >= a + 1 && R <= b &&
        mxR0[blk] < rx && mnR1[blk] > rx && mxC0[blk] < cx && mnC1[blk] > cx &&
        mxR0[blk] <= ry && mnR1[blk] >= ry && mxC0[blk] <= cy && mnC1[blk] >= cy) {
      // every k in this block: bbox unchanged (x interior, y inside) -> nothing to do
      rmin = bR0[R]; rmax = bR1[R]; cmin = bC0[R]; cmax = bC1[R];   // still == P'_R
      k = R + 1;
      continue;
    }
    if (bArea[k] == k) --zeros;                 // drop old contribution
    if (k > a + 1) {                            // participant k-1 joins (unchanged seat)
      int t = k - 1, rr = pr[t], cc = pc[t];
      if (rr < rmin) rmin = rr;
      if (rr > rmax) rmax = rr;
      if (cc < cmin) cmin = cc;
      if (cc > cmax) cmax = cc;
    }
    long long ar = (long long)(rmax - rmin + 1) * (cmax - cmin + 1);
    if (ar > (long long)N_) die("area > HW");
    bR0[k] = rmin; bR1[k] = rmax; bC0[k] = cmin; bC1[k] = cmax;
    bArea[k] = (int)ar;
    work++;
    if (ar == k) ++zeros;
    if (blk < dirtyLo) dirtyLo = blk;
    if (blk > dirtyHi) dirtyHi = blk;
    ++k;
  }
  std::swap(pr[a], pr[b]);
  std::swap(pc[a], pc[b]);
  for (int bb = dirtyLo; bb <= dirtyHi; ++bb) buildBlock(bb);
  if (dbg) std::fprintf(stderr, "[seats] swap %d %d -> %d (work=%lld)\n", a, b, zeros, work);
  return zeros;
}
