// UOJ #748 【UNR #6】机器人表演 —— 确定化精确计数（A 全局唯一编号版）
// 标准 IO + main；只读 stdin，绝不提交。
// 模型（已全域穷举坐实）：T 由 S 经 t 次操作得到 <=> 把 S 嵌成 T 的子序列时，
//   补集 E（恰 2t 个字符，按 T 序）是 Dyck 词（逐前缀 #0>=#1 且总数相等）。
// 计数：对 NFA 做子集构造（状态 = 可达匹配长度集合 A + 当前前缀余额 B），
//   每个 T 恰好一条确定路径 => 不重不漏。
// 本版相对 748c 的唯一结构改动（用户点名未测项）：
//   给每个出现过的 A（Dyck 前缀状态位集）分配本层全局唯一 int id，
//   状态键从「W 字位集 + B」压成单个 uint64 = (id << 11) | Boff。
//   => 状态表哈希/比较从 5 字降为 1 字，表项从 40B 降到 12B。
//   代价：每步多一次 A->id 查表（W 字，但表只装「不同 A 的个数」个条目）。
//   语义（状态集合、转移、剪枝）与 748c 逐字等价。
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
int Ltot;         /* n + 2t */

/* ---------- 状态表：键 = (idA << BITS) | Boff，单字 ---------- */
static std::vector<uint64_t> ck, nk;
static std::vector<int> cv, nv;
static size_t cN, nN;
static std::vector<uint32_t> slot, stamp;
static size_t cap, capMask;
static uint32_t gen;

/* ---------- A 池 + A->id 开放寻址哈希（每层重建） ---------- */
static std::vector<uint64_t> aCur, aNxt; /* 唯一 A 位集，nA*W */
static size_t aN, aNN;
static std::vector<uint32_t> aSlot, aStamp;
static size_t aCap, aCapMask;
static uint32_t aGen;

static std::vector<uint64_t> allowTab; /* (B+OFF)*W : {i: bs[i] <= B} */
static int OFF;
static uint64_t srcMask[2][8];

static inline uint64_t hashWords(const uint64_t *k) {
  uint64_t h = 0x9e3779b97f4a7c15ULL;
  for (int i = 0; i < W; i++) { h ^= k[i]; h *= 0x100000001b3ULL; h ^= h >> 29; }
  h ^= h >> 33; h *= 0xff51afd7ed558ccdULL; h ^= h >> 29;
  return h;
}
static inline uint64_t mix1(uint64_t x) {
  x ^= x >> 30; x *= 0xbf58476d1ce4e5b9ULL;
  x ^= x >> 27; x *= 0x94d049bb133111ebULL;
  x ^= x >> 31;
  return x;
}

static void aGrow() {
  size_t nc = aCap * 2;
  aSlot.assign(nc, 0);
  aStamp.assign(nc, 0);
  aGen = 1;
  aCap = nc; aCapMask = nc - 1;
  for (size_t i = 0; i < aNN; i++) {
    const uint64_t *k = &aNxt[i * (size_t)W];
    uint64_t h = hashWords(k);
    size_t s = h & aCapMask;
    while (aStamp[s] == aGen) s = (s + 1) & aCapMask;
    aStamp[s] = aGen; aSlot[s] = (uint32_t)i;
  }
}

/* 返回 A 的 id；未见过的 A 追加进下一层 A 池 */
static inline uint32_t aFindOrAdd(const uint64_t *k) {
  if (aNN * 2 >= aCap) aGrow();
  uint64_t h = hashWords(k);
  size_t s = h & aCapMask;
  for (;;) {
    if (aStamp[s] != aGen) {
      aStamp[s] = aGen; aSlot[s] = (uint32_t)aNN;
      if ((aNN + 1) * (size_t)W > aNxt.size())
        aNxt.resize(((aNN + 1) * (size_t)W) * 2, 0);
      memcpy(&aNxt[aNN * (size_t)W], k, (size_t)W * 8);
      return (uint32_t)aNN++;
    }
    uint32_t id = aSlot[s];
    if (!memcmp(&aNxt[(size_t)id * (size_t)W], k, (size_t)W * 8)) return id;
    s = (s + 1) & aCapMask;
  }
}

static void tabInit(size_t c) {
  cap = c; capMask = c - 1;
  slot.assign(cap, 0); stamp.assign(cap, 0); gen = 1;
  nk.assign(cap, 0); nv.assign(cap, 0);
  ck.assign(cap, 0); cv.assign(cap, 0);
}

static void tabGrow() {
  size_t nc = cap * 2;
  size_t oldN = nN;
  std::vector<uint64_t> ok(nk.begin(), nk.begin() + (long)oldN);
  std::vector<int> ov(nv.begin(), nv.begin() + (long)oldN);
  cap = nc; capMask = nc - 1;
  slot.assign(cap, 0); stamp.assign(cap, 0); gen = 1;
  nk.assign(cap, 0); nv.assign(cap, 0);
  nN = 0;
  for (size_t i = 0; i < oldN; i++) {
    uint64_t key = ok[i], h = mix1(key);
    size_t s = h & capMask;
    while (stamp[s] == gen) s = (s + 1) & capMask;
    stamp[s] = gen; slot[s] = (uint32_t)nN;
    nk[nN] = key; nv[nN] = ov[i]; nN++;
  }
}

static inline void nxtClear() {
  gen++;
  nN = 0;
  if (gen == 0) { std::fill(stamp.begin(), stamp.end(), 0); gen = 1; }
}

static inline void nxtAdd(uint64_t key, int v) {
  if (nN * 2 >= cap) tabGrow();
  uint64_t h = mix1(key);
  size_t s = h & capMask;
  for (;;) {
    if (stamp[s] != gen) {
      stamp[s] = gen; slot[s] = (uint32_t)nN;
      nk[nN] = key; nv[nN] = v; nN++;
      return;
    }
    uint32_t id = slot[s];
    if (nk[id] == key) {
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
  W = (n + BITS + 64) / 64; /* 位集 A 所需字数（本题 n<=300 => W=5） */

  int mn = -Ltot - 3, mx = Ltot + 3;
  OFF = -mn;
  int span = mx - mn + 1;
  /* 不静默 clamp：本题约束外（W>8 或余额域装不进 BITS 位）直接报错退出 */
  if (W > 8 || span > (1 << BITS)) {
    fprintf(stderr, "out of constraints: n=%d t=%d W=%d span=%d\n", n, t, W, span);
    return 2;
  }
  allowTab.assign((size_t)span * (size_t)W, 0);
  for (int v = mn; v <= mx; v++) {
    uint64_t *row = &allowTab[(size_t)(v + OFF) * (size_t)W];
    for (int i = 0; i <= n; i++)
      if (bs[i] <= v) row[i >> 6] |= 1ULL << (i & 63);
  }
  memset(srcMask, 0, sizeof(srcMask));
  for (int i = 0; i < n; i++) srcMask[S[i] - '0'][i >> 6] |= 1ULL << (i & 63);

  tabInit(1 << 12);
  /* A 池：初始只有 A={0} */
  aCap = 1 << 10; aCapMask = aCap - 1; aGen = 1;
  aSlot.assign(aCap, 0); aStamp.assign(aCap, 0);
  aCur.assign((size_t)aCap * (size_t)W, 0);
  aNxt.assign((size_t)aCap * (size_t)W, 0);
  aN = 1;
  aCur[0] = 1ULL;
  ck[0] = ((uint64_t)0 << BITS) | (uint64_t)(0 + OFF);
  cv[0] = 1;
  cN = 1;

  const int targetB = bs[n];
  int targetOff = targetB + OFF;
  const int nwHi = (n + 1) >> 6;
  const int nHiMask = (n + 1) & 63;

  for (int d = 0; d < Ltot; d++) {
    nxtClear();
    aNN = 0;
    aGen++;
    if (aGen == 0) { std::fill(aStamp.begin(), aStamp.end(), 0); aGen = 1; }
    int rem = Ltot - d - 1;
    int lo = n - rem; if (lo < 0) lo = 0;
    uint64_t loClearW[8];
    for (int i = 0; i < W; i++) loClearW[i] = ~0ULL;
    for (int i = 0; i < lo && i <= n; i++) loClearW[i >> 6] &= ~(1ULL << (i & 63));
    for (size_t si = 0; si < cN; si++) {
      uint64_t key = ck[si];
      uint32_t id = (uint32_t)(key >> BITS);
      int Boff = (int)(key & ((1ULL << BITS) - 1));
      const uint64_t *A = &aCur[(size_t)id * (size_t)W];
      int B = Boff - OFF;
      int val = cv[si];
      for (int c = 0; c < 2; c++) {
        int B2 = B + (c == 0 ? 1 : -1);
        int B2off = B2 + OFF;
        if (B2off < 0 || B2off >= span) continue;
        int diff = targetB - B2;
        if (diff < 0) diff = -diff;
        if (diff > rem) continue;
        uint64_t ns[8];
        if (c == 0) {
          memcpy(ns, A, (size_t)W * 8);
        } else {
          const uint64_t *am = &allowTab[(size_t)B2off * (size_t)W];
          for (int i = 0; i < W; i++) ns[i] = A[i] & am[i];
        }
        uint64_t carry = 0;
        for (int i = 0; i < W; i++) {
          uint64_t m = A[i] & srcMask[c][i];
          ns[i] |= (m << 1) | carry;
          carry = m >> 63;
        }
        for (int i = 0; i < W; i++) ns[i] &= loClearW[i];
        if (nHiMask) ns[nwHi] &= (1ULL << nHiMask) - 1; else ns[nwHi] = 0;
        for (int i = nwHi + 1; i < W; i++) ns[i] = 0;
        bool empty = true;
        for (int i = 0; i < W; i++) if (ns[i]) { empty = false; break; }
        if (empty) continue;
        uint32_t id2 = aFindOrAdd(ns);
        nxtAdd(((uint64_t)id2 << BITS) | (uint64_t)B2off, val);
      }
    }
    std::swap(ck, nk);
    std::swap(cv, nv);
    std::swap(aCur, aNxt);
    aN = aNN;
    if (ck.size() < cap) ck.resize(cap, 0);
    if (nk.size() < cap) nk.resize(cap, 0);
    if (cv.size() < cap) cv.resize(cap, 0);
    if (nv.size() < cap) nv.resize(cap, 0);
    if (aCur.size() < aN * (size_t)W) aCur.resize(aN * (size_t)W + (size_t)W, 0);
    if (aNxt.size() < aN * (size_t)W) aNxt.resize(aN * (size_t)W + (size_t)W, 0);
    cN = nN;
    if (cN == 0) break;
  }

  int ans = 0;
  for (size_t si = 0; si < cN; si++) {
    uint64_t key = ck[si];
    if ((int)(key & ((1ULL << BITS) - 1)) != targetOff) continue;
    uint32_t id = (uint32_t)(key >> BITS);
    const uint64_t *A = &aCur[(size_t)id * (size_t)W];
    if (!((A[n >> 6] >> (n & 63)) & 1ULL)) continue;
    ans += cv[si];
    if (ans >= MOD) ans -= MOD;
  }
  printf("%d\n", ans);
  return 0;
}
