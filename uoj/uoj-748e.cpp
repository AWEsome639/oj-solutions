// UOJ #748 【UNR #6】机器人表演 —— 确定化精确计数（紧凑状态 + 安全剪枝版）
// 标准 IO + main；只读 stdin，绝不提交。
// 模型（已全域穷举坐实）：T 由 S 经 t 次操作得到 <=> 把 S 嵌成 T 的子序列时，
//   补集 E（恰 2t 个字符，按 T 序）是 Dyck 词（逐前缀 #0>=#1 且总数相等）。
// 计数：对 NFA 做子集构造（状态 = 可达匹配长度集合 A + 当前前缀余额 B），
//   每个 T 恰好一条确定路径 => 不重不漏。
// 本版相对 748b 的三处改动（都是常数/剪枝，不改语义）：
//   1) W 由「固定 5 字」改为「按 n 精确取字」：n=100 时 5 字 -> 2 字（转移与哈希同步变短）
//   2) B 打包进状态末字的高位空闲位 => 状态键就是整字数组本身，不再单独占字段
//   3) 自写开放寻址哈希（密集键数组 + 代际戳），替掉 unordered_map<St,int>
//   4) 安全剪枝：i < n-(L-q) 必到不了 n（匹配每步至多 +1）⇒ 直接清零；
//      |bs[n]-B| > 剩余步数 的整态丢弃
// 编译: g++ -O2 -std=c++14 -Wall -Wextra -I <shim>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <vector>
const int MOD = 998244353;
static const int MAXN = 305;
static const int BITS = 11; /* 余额偏移编码位宽: 2*900+5 < 2048 */

int n, t;
char S[MAXN + 2];
int bs[MAXN + 2]; /* bs[0..n] */
int W;            /* 每状态字数 */
int SH;           /* 余额塞入末字时的左移量 */
int Ltot;         /* n + 2t */

static std::vector<uint64_t> ck, nk; /* 密集键: 当前层 / 下一层 */
static std::vector<int> cv, nv;      /* 方案数 */
static size_t cN, nN;

static std::vector<uint32_t> slot, stamp;
static size_t cap, capMask;
static uint32_t gen;
static std::vector<uint64_t> allowTab; /* (B+OFF)*W : {i: bs[i] <= B} */
static int OFF;
static uint64_t srcMask[2][8];
static int loBoundAt[MAXN * 3]; /* 每层下界 */

static inline uint64_t hashk(const uint64_t *k) {
  uint64_t h = 0x9e3779b97f4a7c15ULL;
  for (int i = 0; i < W; i++) { h ^= k[i]; h *= 0x100000001b3ULL; h ^= h >> 29; }
  h ^= h >> 33; h *= 0xff51afd7ed558ccdULL; h ^= h >> 29;
  return h;
}

static void tabInit(size_t c) {
  cap = c; capMask = c - 1;
  slot.assign(cap, 0);
  stamp.assign(cap, 0);
  gen = 1;
  nk.assign(cap * (size_t)W, 0);
  nv.assign(cap, 0);
  ck.assign(cap * (size_t)W, 0);
  cv.assign(cap, 0);
}

static void tabGrow() {
  size_t nc = cap * 2;
  size_t oldN = nN;
  std::vector<uint64_t> ok(nk.begin(), nk.begin() + (long)(oldN * (size_t)W));
  std::vector<int> ov(nv.begin(), nv.begin() + (long)oldN);
  cap = nc; capMask = nc - 1;
  slot.assign(cap, 0);
  stamp.assign(cap, 0);
  gen = 1;
  nk.assign(cap * (size_t)W, 0);
  nv.assign(cap, 0);
  nN = 0;
  for (size_t i = 0; i < oldN; i++) {
    const uint64_t *k = &ok[i * (size_t)W];
    uint64_t h = hashk(k);
    size_t s = h & capMask;
    while (stamp[s] == gen) s = (s + 1) & capMask;
    stamp[s] = gen; slot[s] = (uint32_t)nN;
    memcpy(&nk[nN * (size_t)W], k, (size_t)W * 8);
    nv[nN] = ov[i];
    nN++;
  }
}

/* 下一层清零（代际戳，O(1)） */
static inline void nxtClear() {
  gen++;
  nN = 0;
  if (gen == 0) { std::fill(stamp.begin(), stamp.end(), 0); gen = 1; }
}

static inline void nxtAdd(const uint64_t *k, int v) {
  if (nN * 2 >= cap) tabGrow();
  uint64_t h = hashk(k);
  size_t s = h & capMask;
  for (;;) {
    if (stamp[s] != gen) {
      stamp[s] = gen;
      slot[s] = (uint32_t)nN;
      memcpy(&nk[nN * (size_t)W], k, (size_t)W * 8);
      nv[nN] = v;
      nN++;
      return;
    }
    uint32_t id = slot[s];
    if (!memcmp(&nk[(size_t)id * (size_t)W], k, (size_t)W * 8)) {
      int x = nv[id] + v;
      if (x >= MOD) x -= MOD;
      nv[id] = x;
      return;
    }
    s = (s + 1) & capMask;
  }
}

int main() {
  if (scanf("%d %d", &n, &t) != 2) return 0;
  if (scanf("%s", S) != 1) return 0;
  bs[0] = 0;
  for (int i = 0; i < n; i++) bs[i + 1] = bs[i] + (S[i] == '0' ? 1 : -1);
  Ltot = n + 2 * t;
  W = (n + BITS + 64) / 64; /* 保证末字高位至少留 BITS 个空闲位 */
  if (W > 8) W = 8;
  SH = 64 * W - BITS;

  int mn = -Ltot - 3, mx = Ltot + 3;
  OFF = -mn;
  int span = mx - mn + 1;
  allowTab.assign((size_t)span * (size_t)W, 0);
  for (int v = mn; v <= mx; v++) {
    uint64_t *row = &allowTab[(size_t)(v + OFF) * (size_t)W];
    for (int i = 0; i <= n; i++)
      if (bs[i] <= v) row[i >> 6] |= 1ULL << (i & 63);
  }
  memset(srcMask, 0, sizeof(srcMask));
  for (int i = 0; i < n; i++) srcMask[S[i] - '0'][i >> 6] |= 1ULL << (i & 63);

  size_t guess = 1 << 12;
  tabInit(guess);
  /* 初始状态: A={0}, B=0 */
  {
    uint64_t k[8];
    memset(k, 0, sizeof(k));
    k[0] = 1ULL;
    k[W - 1] |= (uint64_t)(0 + OFF) << SH;
    ck.assign(cap * (size_t)W, 0);
    memcpy(&ck[0], k, (size_t)W * 8);
    cv[0] = 1;
    cN = 1;
  }

  const int targetB = bs[n];
  int targetOff = targetB + OFF;
  /* 匹配长度上界: 位 i 在 (n+1)>>6 字里的保留位数 */
  const int nwHi = (n + 1) >> 6;
  const int nHiMask = (n + 1) & 63;

  for (int d = 0; d < Ltot; d++) {
    nxtClear();
    int rem = Ltot - d - 1;          /* 走完这一位后还剩多少步 */
    int lo = n - rem; if (lo < 0) lo = 0;
    loBoundAt[d] = lo;
    uint64_t loClearW[8];
    for (int i = 0; i < W; i++) loClearW[i] = ~0ULL;
    /* 清掉位 < lo: 这些 i 再也不可能匹配到 n */
    for (int i = 0; i < lo && i <= n; i++) loClearW[i >> 6] &= ~(1ULL << (i & 63));
    for (size_t si = 0; si < cN; si++) {
      uint64_t kk[8];
      memcpy(kk, &ck[si * (size_t)W], (size_t)W * 8);
      int Boff = (int)(kk[W - 1] >> SH);
      kk[W - 1] &= (1ULL << SH) - 1;
      int B = Boff - OFF;
      int val = cv[si];
      for (int c = 0; c < 2; c++) {
        int B2 = B + (c == 0 ? 1 : -1);
        int B2off = B2 + OFF;
        if (B2off < 0 || B2off >= span) continue;
        /* 余额可达性剪枝: 剩余 rem 步内回不到 targetB 就丢 */
        int diff = targetB - B2;
        if (diff < 0) diff = -diff;
        if (diff > rem) continue;
        uint64_t ns[8];
        if (c == 0) {
          memcpy(ns, kk, (size_t)W * 8);
        } else {
          const uint64_t *am = &allowTab[(size_t)B2off * (size_t)W];
          for (int i = 0; i < W; i++) ns[i] = kk[i] & am[i];
        }
        uint64_t carry = 0;
        for (int i = 0; i < W; i++) {
          uint64_t m = kk[i] & srcMask[c][i];
          ns[i] |= (m << 1) | carry;
          carry = m >> 63;
        }
        for (int i = 0; i < W; i++) ns[i] &= loClearW[i];
        /* 截断位 > n */
        if (nHiMask) ns[nwHi] &= (1ULL << nHiMask) - 1; else ns[nwHi] = 0;
        for (int i = nwHi + 1; i < W; i++) ns[i] = 0;
        bool empty = true;
        for (int i = 0; i < W; i++) if (ns[i]) { empty = false; break; }
        if (empty) continue;
        ns[W - 1] |= (uint64_t)B2off << SH;
        nxtAdd(ns, val);
      }
    }
    std::swap(ck, nk);
    std::swap(cv, nv);
    /* 换过来的一侧可能还是旧容量（tabGrow 只扩当前写侧）=> 补齐，否则越界写 */
    if (ck.size() < cap * (size_t)W) ck.resize(cap * (size_t)W, 0);
    if (nk.size() < cap * (size_t)W) nk.resize(cap * (size_t)W, 0);
    if (cv.size() < cap) cv.resize(cap, 0);
    if (nv.size() < cap) nv.resize(cap, 0);
    cN = nN;
    if (cN == 0) break;
  }

  int ans = 0;
  for (size_t si = 0; si < cN; si++) {
    const uint64_t *kk = &ck[si * (size_t)W];
    if ((int)(kk[W - 1] >> SH) != targetOff) continue;
    if (!((kk[n >> 6] >> (n & 63)) & 1ULL)) continue;
    ans += cv[si];
    if (ans >= MOD) ans -= MOD;
  }
  printf("%d\n", ans);
  return 0;
}
