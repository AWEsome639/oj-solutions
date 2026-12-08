// UOJ #759 【IOI2022】无线电信号塔 (Radio Towers) -- 函数式通信题
// uoj-759b.cpp : N,Q <= 1e5 目标 O((N+Q) log N) ; 只实现 init / max_towers
//
// 沿用的已证结论（上一轮 155,584 询问 0 错）:
//  1) 两两可通信 <=> 相邻两项可通信 => 答案 = 最多能选多少两两"不交"的段
//  2) 段 (L_i,R_i): L_i/R_i = 左右最近的 H >= H_i+D 的位置 (-1 / n 表示没有)
//     i<j 可通信 <=> R_i <= L_j ; 段族层叠(不交或包含) => 答案 = 极小段的个数
//  3) 全数组意义下 i 极小 <=> W_i >= D,
//     W_i = min( max(H[p_i..i-1]), max(H[i+1..q_i]) ) - H_i
//     p_i/q_i = 左右最近的严格更矮位置 (没有则该侧 = +INF)
//  4) 区间 [L,R] 只需再补至多 2 个被区间外挡住的塔:
//     cL = argmin_{i in [L,R]} (R_i(D), H_i),  cR = argmin_{i in [L,R]} (-L_i(D), H_i)
//     答案 = #{i in [L,R] : W_i >= D} + [cL 补] + [cR 补]
//
// 本轮补上的唯一缺口（动态区间 argmin）:
//  记 k* = min_{i in [L,R]} R_i(D)。因为 R_i = 首个 t>i 且 H_t >= H_i+D，有
//     min R_i = 最小的 k 使 max_{L<=i<t<=k}(H_t - H_i) >= D ,
//  而 "前缀 [L,k] 内的最大增幅" 是线段树的结合律信息 (mn,mx,best) =>
//  线段树二分一次 O(log N) 得到 k*（不必对每个 D 建版本）。
//  再有：R_i = k*  <=>  i < k* 且 H_i <= H_{k*} - D；k* 的定义保证每个
//  i in [L,k*-1] 只要 H_i <= H_{k*}-D 就必有 R_i = k*，于是
//     cL = argmin_{i in [L, min(R,k*-1)]} H_i   （并列由 H 互不相同唯一化）
//  cR 由把数组翻转后的同一套结构对称得到（max L_i = n-1 - min R'_j）。
//  => 每个询问 O(log N)，不再依赖"对每个 D 建持久化版本"。
//
// 约定: H 互不相同 (题面保证)、D >= 1、答案至少 1 (单点)，无任何 clamp。
#include "towers.h"

#include <algorithm>
#include <climits>
#include <vector>

namespace {

const long long INFBEST = -(1LL << 60);  // 结合律里的 -inf
const long long INFH = (1LL << 50);      // "该侧没有更矮塔" 的 +inf
const int INFMN = (1 << 30);             // 中性元 mn

// ---------- 结合律信息 (mn, argmn, mx, best=max_{i<t}(H_t-H_i)) ----------
struct Nd {
  int mn, argmn, mx;
  long long best;
};

inline Nd neutralNd() {
  Nd r;
  r.mn = INFMN;
  r.argmn = -1;
  r.mx = -INFMN;
  r.best = INFBEST;
  return r;
}

inline Nd mergeNd(const Nd& a, const Nd& b) {
  Nd c;
  if (a.mn <= b.mn) {
    c.mn = a.mn;
    c.argmn = a.argmn;
  } else {
    c.mn = b.mn;
    c.argmn = b.argmn;
  }
  c.mx = a.mx > b.mx ? a.mx : b.mx;
  c.best = a.best;
  if (b.best > c.best) c.best = b.best;
  const long long cross = (long long)b.mx - (long long)a.mn;
  if (cross > c.best) c.best = cross;
  return c;
}

// ---------- 线段树: 区间 mn/argmin/mx, 区间最大增幅, 两个二分 ----------
struct Tree {
  int base;
  std::vector<Nd> t;

  void init(const std::vector<int>& a) {
    const int n = (int)a.size();
    base = 1;
    while (base < n) base <<= 1;
    t.assign((size_t)(2 * base), neutralNd());
    for (int i = 0; i < n; ++i) {
      t[(size_t)(base + i)].mn = a[(size_t)i];
      t[(size_t)(base + i)].mx = a[(size_t)i];
      t[(size_t)(base + i)].argmn = i;
    }
    for (int i = base - 1; i >= 1; --i) t[(size_t)i] = mergeNd(t[(size_t)(2 * i)], t[(size_t)(2 * i + 1)]);
  }

  // 把 [l,r] 的规范节点按从左到右顺序写入 out, 返回个数
  int collect(int l, int r, int* out) const {
    int lb[64], rb[64];
    int lc = 0, rc = 0;
    int a = l + base, b = r + base;
    while (a <= b) {
      if ((a & 1) != 0) lb[lc++] = a++;
      if ((b & 1) == 0) rb[rc++] = b--;
      a >>= 1;
      b >>= 1;
    }
    int cnt = 0;
    for (int i = 0; i < lc; ++i) out[cnt++] = lb[i];
    for (int i = rc - 1; i >= 0; --i) out[cnt++] = rb[i];
    return cnt;
  }

  Nd rangeNd(int l, int r) const {
    int buf[64];
    const int c = collect(l, r, buf);
    Nd acc = neutralNd();
    for (int i = 0; i < c; ++i) acc = mergeNd(acc, t[(size_t)buf[i]]);
    return acc;
  }

  int argminPos(int l, int r) const { return rangeNd(l, r).argmn; }
  long long minValue(int l, int r) const { return rangeNd(l, r).mn; }

  // [l,r] 内第一个 H >= target 的位置, 没有返回 -1
  int firstPosGE(int l, int r, long long target) const {
    if (l > r) return -1;
    int buf[64];
    const int c = collect(l, r, buf);
    for (int i = 0; i < c; ++i) {
      const int node = buf[i];
      if ((long long)t[(size_t)node].mx >= target) {
        int cur = node;
        while (cur < base) {
          const int lch = 2 * cur;
          if ((long long)t[(size_t)lch].mx >= target)
            cur = lch;
          else
            cur = lch + 1;
        }
        return cur - base;
      }
    }
    return -1;
  }

  // 最小的 k in [L+1, hi], 使 max_{L<=i<t<=k}(H_t-H_i) >= D ; 没有返回 -1
  int firstKIncrease(int L, int hi, long long D) const {
    if (L + 1 > hi) return -1;
    int buf[64];
    const int c = collect(L, hi, buf);  // 必须含 L 本身: 增幅对 (L,t) 才算
    Nd acc = neutralNd();
    for (int i = 0; i < c; ++i) {
      const int node = buf[i];
      const Nd m = mergeNd(acc, t[(size_t)node]);
      if (m.best >= D) {
        int cur = node;
        while (cur < base) {
          const int lch = 2 * cur;
          const Nd lm = mergeNd(acc, t[(size_t)lch]);
          if (lm.best >= D) {
            cur = lch;
          } else {
            acc = lm;
            cur = lch + 1;
          }
        }
        return cur - base;
      }
      acc = m;
    }
    return -1;
  }
};

// ---------- 可持久化线段树: #{i in [L,R] : W_i >= D} ----------
struct CountTree {
  std::vector<int> lc, rc, cnt;
  std::vector<int> root;  // root[i] = 前 i 个塔的版本
  int m = 0;

  void init(const std::vector<long long>& sortedVals, const std::vector<int>& rankOfPos) {
    m = (int)sortedVals.size();
    lc.clear();
    rc.clear();
    cnt.clear();
    root.clear();
    lc.push_back(0);
    rc.push_back(0);
    cnt.push_back(0);  // 0 号空节点
    const int n = (int)rankOfPos.size();
    root.reserve((size_t)n + 1);
    root.push_back(0);
    for (int i = 0; i < n; ++i) root.push_back(insert(root[(size_t)i], 0, m - 1, rankOfPos[(size_t)i]));
  }

  int insert(int prev, int l, int r, int pos) {
    const int cur = (int)cnt.size();
    lc.push_back(lc[(size_t)prev]);
    rc.push_back(rc[(size_t)prev]);
    cnt.push_back(cnt[(size_t)prev] + 1);
    if (l < r) {
      const int mid = (l + r) >> 1;
      if (pos <= mid) {
        const int nl = insert(lc[(size_t)prev], l, mid, pos);
        lc[(size_t)cur] = nl;
      } else {
        const int nr = insert(rc[(size_t)prev], mid + 1, r, pos);
        rc[(size_t)cur] = nr;
      }
    }
    return cur;
  }

  int queryGE(int hiNode, int loNode, int l, int r, int pos) const {
    if (r < pos) return 0;
    if (pos <= l) return cnt[(size_t)hiNode] - cnt[(size_t)loNode];
    const int mid = (l + r) >> 1;
    return queryGE(lc[(size_t)hiNode], lc[(size_t)loNode], l, mid, pos) +
           queryGE(rc[(size_t)hiNode], rc[(size_t)loNode], mid + 1, r, pos);
  }

  // 值 >= D 的个数, i in [L,R]
  int countAtLeast(int L, int R, long long D) const {
    const int pos = (int)(std::lower_bound(vals.begin(), vals.end(), D) - vals.begin());
    if (pos >= m) return 0;
    return queryGE(root[(size_t)R + 1], root[(size_t)L], 0, m - 1, pos);
  }

  std::vector<long long> vals;  // 压缩值表 (升序)
};

// ---------- 全局 ----------
int N_ = 0;
std::vector<int> H_;
std::vector<int> pLow_, qLow_;      // 左右最近严格更矮
std::vector<long long> W_;
Tree treeOrig_, treeRev_;
CountTree cntTree_;

int minRiPos(int L, int R, long long D) {
  // 返回 min_{i in [L,R]} R_i 的"位置"(n_ 表示没有)；只用于 cL 的截断
  const int n = N_;
  const int hi = std::min(R + 1, n - 1);
  int k = -1;
  if (L + 1 <= hi) k = treeOrig_.firstKIncrease(L, hi, D);
  if (k < 0) {
    // 区间内没有 R_i <= R+1: 最小者 = 右侧第一个 H >= minH + D 的塔
    if (R + 2 <= n - 1) {
      const long long minH = treeOrig_.minValue(L, R);
      const int t = treeOrig_.firstPosGE(R + 2, n - 1, minH + D);
      k = (t < 0) ? n : t;
    } else {
      k = n;
    }
  }
  return k;
}

int minRiPosRev(int L2, int R2, long long D) {
  // 翻转数组上的同一件事: 返回 min_{j in [L2,R2]} R'_j
  const int n = N_;
  const int hi = std::min(R2 + 1, n - 1);
  int k = -1;
  if (L2 + 1 <= hi) k = treeRev_.firstKIncrease(L2, hi, D);
  if (k < 0) {
    if (R2 + 2 <= n - 1) {
      const long long minH = treeRev_.minValue(L2, R2);
      const int t = treeRev_.firstPosGE(R2 + 2, n - 1, minH + D);
      k = (t < 0) ? n : t;
    } else {
      k = n;
    }
  }
  return k;
}

bool restrictedOK(int c, int L, int R, long long D) {
  // L_c / R_c 现算 (只需 2 次祖先方向的二分)
  const int n = N_;
  int rc = treeOrig_.firstPosGE(c + 1, n - 1, (long long)H_[(size_t)c] + D);
  if (rc < 0) rc = n;
  int lc;
  if (c == 0) {
    lc = -1;
  } else {
    const int j = treeRev_.firstPosGE(n - c, n - 1, (long long)H_[(size_t)c] + D);
    lc = (j < 0) ? -1 : (n - 1 - j);
  }
  const bool leftOK = !(pLow_[(size_t)c] >= L && pLow_[(size_t)c] > lc);
  const bool rightOK = !(qLow_[(size_t)c] <= R && qLow_[(size_t)c] < rc);
  return leftOK && rightOK;
}

}  // namespace

void init(int N, std::vector<int> H) {
  N_ = N;
  H_ = H;

  // 1) 左右最近严格更矮 (单调栈)
  pLow_.assign((size_t)N, -1);
  qLow_.assign((size_t)N, N);
  {
    std::vector<int> st;
    st.reserve((size_t)N);
    for (int i = 0; i < N; ++i) {
      while (!st.empty() && H_[(size_t)st.back()] > H_[(size_t)i]) st.pop_back();
      pLow_[(size_t)i] = st.empty() ? -1 : st.back();
      st.push_back(i);
    }
    st.clear();
    for (int i = N - 1; i >= 0; --i) {
      while (!st.empty() && H_[(size_t)st.back()] > H_[(size_t)i]) st.pop_back();
      qLow_[(size_t)i] = st.empty() ? N : st.back();
      st.push_back(i);
    }
  }

  // 2) 两棵线段树 (正序 / 翻转)
  treeOrig_.init(H_);
  {
    std::vector<int> Hr((size_t)N);
    for (int i = 0; i < N; ++i) Hr[(size_t)i] = H_[(size_t)(N - 1 - i)];
    treeRev_.init(Hr);
  }

  // 3) W_i (全数组意义下的极小阈值)
  W_.assign((size_t)N, 0);
  for (int i = 0; i < N; ++i) {
    const int p = pLow_[(size_t)i];
    const int q = qLow_[(size_t)i];
    long long mxL = INFH;
    long long mxR = INFH;
    if (p >= 0) mxL = treeOrig_.rangeNd(p, i - 1).mx;  // 含 p_i 无害 (它更矮)
    if (q <= N - 1) mxR = treeOrig_.rangeNd(i + 1, q).mx;
    long long best = mxL < mxR ? mxL : mxR;
    W_[(size_t)i] = best - (long long)H_[(size_t)i];
  }

  // 4) 可持久化线段树: 按位置建版本, 值域 = W 的压缩
  std::vector<long long> vals(W_);
  std::sort(vals.begin(), vals.end());
  vals.erase(std::unique(vals.begin(), vals.end()), vals.end());
  std::vector<int> rankOfPos((size_t)N);
  for (int i = 0; i < N; ++i) {
    rankOfPos[(size_t)i] = (int)(std::lower_bound(vals.begin(), vals.end(), W_[(size_t)i]) - vals.begin());
  }
  cntTree_.vals = vals;
  cntTree_.init(vals, rankOfPos);
}

int max_towers(int L, int R, int D) {
  const long long d = D;
  int ans = cntTree_.countAtLeast(L, R, d);

  // ---- 左补丁: cL = argmin_H over [L, min(R, k*-1)] ----
  {
    const int k = minRiPos(L, R, d);
    int right = R;
    if (k - 1 < right) right = k - 1;
    const int cL = treeOrig_.argminPos(L, right);
    if (W_[(size_t)cL] < d && restrictedOK(cL, L, R, d)) ++ans;

    // ---- 右补丁: 翻转对称 ----
    const int L2 = N_ - 1 - R;
    const int R2 = N_ - 1 - L;
    const int k2 = minRiPosRev(L2, R2, d);
    const int mStar = N_ - 1 - k2;  // = max L_i (k2 = N_ 时得 -1)
    const int left = (mStar + 1 > L) ? (mStar + 1) : L;
    const int cR = treeOrig_.argminPos(left, R);
    if (cR != cL && W_[(size_t)cR] < d && restrictedOK(cR, L, R, d)) ++ans;
  }

  return ans;
}
