// UOJ #703 赵云八卦阵 —— 线性基 + 分段 DP
#include <functional>
#include <algorithm>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <queue>
#include <deque>
#include <numeric>
#include <tuple>
#include <array>
#include <cstdlib>
#include <cmath>
#include <utility>
#include <iostream>
#include <limits>
//
// 结论（推导见 uoj-703.md）：
//   删除不增加能力（可先做完全部修改再删），故第 i 位最终取值集合
//   C_i = a_i xor span(a_1..a_{i-1})，且各位置的选择互相独立；
//   问题 = 在这些 coset 里按原顺序挑尽量长的严格上升子序列。
//
// 关键结构：只有线性基维数增加的位置（关键点）有影响，最多 60 个。
//   段 t = 关键点 p_t 之后、p_{t+1} 之前的非关键点，其 C_i 都等于
//   插入 p_t 后的线性空间 W_t；而关键点 p_t 自己的 C 是 a_{p_t}+W_{t-1} ⊆ W_t。
//   ⇒ 从后往前 dp：dp[j] = 已处理后缀里选 j 个关键点时，链首值最大能是多少；
//      每段非关键点整体「往前挪 cnt 名」（值域是 W_t，按约化基的编号即有序），
//      关键点则求 coset 内 < dp[j] 的最大值。
//   总复杂度 O(n log V + log^3 V)。
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <climits>

namespace fastio {
const int SZ = (1 << 21) + 1;
char ibuf[SZ], *iS, *iT, obuf[SZ], *oS = obuf, *oT = oS + SZ - 1, c, qu[64];
int f, qr;
#define GC() (iS == iT ? (iT = (iS = ibuf) + fread(ibuf, 1, SZ, stdin), (iS == iT ? EOF : *iS++)) : *iS++)
inline void flush() { fwrite(obuf, 1, oS - obuf, stdout); oS = obuf; }
inline void putc(char x) { *oS++ = x; if (oS == oT) flush(); }
template <class I> inline void gi(I &x) {
  for (f = 1, c = GC(); c < '0' || c > '9'; c = GC()) if (c == '-') f = -1;
  for (x = 0; c >= '0' && c <= '9'; c = GC()) x = x * 10 + (c & 15);
  x *= f;
}
template <class I> inline void print(I x) {
  if (!x) putc('0');
  if (x < 0) putc('-'), x = -x;
  while (x) qu[++qr] = (char)(x % 10 + '0'), x /= 10;
  while (qr) putc(qu[qr--]);
}
struct Flusher { ~Flusher() { flush(); } } ioFlusher;
}  // namespace fastio

using namespace fastio;
typedef long long ll;

const int MAXN = 1000000;
const int LOGV = 60;

static int n;
static ll a[MAXN + 5];
static ll bas[LOGV + 2];                 // 当前约化基，bas[i] 最高位为 i
static ll snap[LOGV + 2][LOGV + 2];      // 每个关键点插入后的基快照（按主元升序）
static int ssz[LOGV + 2];
static int nk;
static int gap[LOGV + 2];                // 段内非关键点个数
static ll keyv[LOGV + 2];                // 关键点的原始值
static ll dp[LOGV + 2];                  // dp[j]：后缀可选 j 个关键点时链首最大值

inline bool basis_add(ll v) {
  for (int i = LOGV; i >= 0; i--) {
    if (!((v >> i) & 1)) continue;
    if (!bas[i]) {
      bas[i] = v;
      for (int j = i - 1; j >= 0; j--)
        if ((bas[i] >> j) & 1) bas[i] ^= bas[j];
      for (int j = i + 1; j <= LOGV; j++)
        if ((bas[j] >> i) & 1) bas[j] ^= bas[i];
      return true;
    }
    v ^= bas[i];
  }
  return false;
}

// 空间 snap[t] 中严格小于 v 的元素个数
inline ll cnt_less(int t, ll v) {
  ll cur = 0, rk = 0;
  for (int i = ssz[t] - 1; i >= 0; i--)
    if ((cur ^ snap[t][i]) < v) cur ^= snap[t][i], rk += 1LL << i;
  return rk;
}

// 空间 snap[t] 中第 k 小（0 起）
inline ll kth(int t, ll k) {
  ll cur = 0;
  for (int i = ssz[t] - 1; i >= 0; i--)
    if ((k >> i) & 1) cur ^= snap[t][i];
  return cur;
}

// coset(keyv ⊕ snap[t]) 中 < lim 的最大值；不存在返回 0（0 恒可达时不冲突：
// 0 只会让链首更小，而 dp 存的是「最大链首」，故不会漏最优）
inline ll pred(int t, ll val, ll lim) {
  ll cur = val;
  for (int i = ssz[t] - 1; i >= 0; i--)
    if ((cur ^ snap[t][i]) < cur) cur ^= snap[t][i];
  if (cur >= lim) return 0;
  for (int i = ssz[t] - 1; i >= 0; i--)
    if ((cur ^ snap[t][i]) < lim) cur ^= snap[t][i];
  return cur;
}

template <class T> inline void upmax(T &x, T y) { if (y > x) x = y; }

int main() {
  gi(n);
  for (int i = 1; i <= n; i++) gi(a[i]);

  for (int i = 1; i <= n; i++) {
    if (basis_add(a[i])) {
      ++nk;
      for (int j = 0; j <= LOGV; j++)
        if (bas[j]) snap[nk][ssz[nk]++] = bas[j];
      keyv[nk] = a[i];
    } else {
      ++gap[nk];
    }
  }

  dp[0] = LLONG_MAX;          // 空链（可接任意大值）
  int suffix_gap = 0;         // 已处理后缀里的非关键点总数
  int ans = 0;
  for (int t = nk; t >= 1; t--) {
    // 1) 先把第 t 段的非关键点整段放到链前面
    if (gap[t]) {
      for (int j = 0; j <= LOGV; j++) {
        if (!dp[j]) continue;
        ll rk = cnt_less(t, dp[j]);
        if (rk < (ll)gap[t]) {
          // 空间里够不到这么多元素：这一段只能塞 rk 个，链到此为止
          upmax(ans, (int)rk + j + suffix_gap + 1);
          dp[j] = 0;
        } else {
          dp[j] = kth(t, rk - gap[t] + 1);
        }
      }
    }
    // 2) 再放关键点 t（用 W_{t-1} 的 span，即 snap[t-1]）
    for (int j = LOGV; j >= 0; j--)
      if (dp[j]) upmax(dp[j + 1], pred(t - 1, keyv[t], dp[j]));
    suffix_gap += gap[t];
  }
  for (int j = 0; j <= nk; j++)
    if (dp[j]) upmax(ans, suffix_gap + j);

  print(ans);
  putc('\n');
  return 0;
}
