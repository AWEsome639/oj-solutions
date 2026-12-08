// UOJ #27 【IOI2014】Gondola  --  function-style submission
// Implements valid / replacement / countReplacement declared in gondola.h.
#include "gondola.h"

#include <algorithm>
#include <cstdlib>
#include <utility>
#include <vector>

namespace {

const int MOD = 1000000009;
const int MAXN = 100000;        // n <= 100000
const int MAXREP = 250001;      // grader's replacementSequence[] capacity
const long long MAXVAL = 1000000000LL;  // 1 <= label <= 1e9

long long modpow(long long b, long long e) {
  b %= MOD;
  long long r = 1;
  while (e > 0) {
    if (e & 1) r = r * b % MOD;
    b = b * b % MOD;
    e >>= 1;
  }
  return r;
}

// Analyse the observation.
//   * all labels distinct, in [1, 1e9]
//   * the cyclic order must be 1,2,...,n (each survivor sits on its own slot)
// Fills slotLabel[s-1] = label observed on slot s; for the "no survivor" case
// (every original gondola broke) any rotation is legal, so g itself is used.
bool analyze(int n, const int* g, std::vector<int>& slotLabel) {
  std::vector<int> s(g, g + n);
  std::sort(s.begin(), s.end());
  for (int i = 1; i < n; i++)
    if (s[i] == s[i - 1]) return false;

  int i0 = -1;
  for (int i = 0; i < n; i++)
    if (g[i] <= n) { i0 = i; break; }

  slotLabel.assign(n, 0);
  if (i0 < 0) {                       // no surviving original: rotation free
    for (int i = 0; i < n; i++) slotLabel[i] = g[i];
    return true;
  }
  const int x = g[i0];                // survivor x, so its slot is x
  for (int j = 0; j < n; j++) {
    const int v = g[(i0 + j) % n];
    const int slot = (x - 1 + j) % n + 1;
    if (v <= n && v != slot) return false;
    slotLabel[slot - 1] = v;
  }
  return true;
}

void checkN(int n) {
  if (n <= 0 || n > MAXN) abort();
}
void checkValues(int n, const int* g) {
  for (int i = 0; i < n; i++)
    if (g[i] < 1 || (long long)g[i] > MAXVAL) abort();
}

}  // namespace

int valid(int n, int inputSeq[]) {
  checkN(n);
  checkValues(n, inputSeq);
  std::vector<int> slotLabel;
  return analyze(n, inputSeq, slotLabel) ? 1 : 0;
}

int replacement(int n, int gondolaSeq[], int replacementSeq[]) {
  checkN(n);
  checkValues(n, gondolaSeq);
  std::vector<int> slotLabel;
  if (!analyze(n, gondolaSeq, slotLabel)) abort();  // contract: always a sequence

  int maxLabel = 0;
  for (int i = 0; i < n; i++) maxLabel = std::max(maxLabel, slotLabel[i]);
  const int m = maxLabel - n;                       // number of breakdowns
  if (m > MAXREP - 1) abort();                      // must fit the grader array

  // q = (event index, slot) for every slot that broke at least once.
  std::vector<std::pair<int, int> > q;
  for (int s = 1; s <= n; s++)
    if (slotLabel[s - 1] > n) q.push_back(std::make_pair(slotLabel[s - 1] - n, s));
  std::sort(q.begin(), q.end());

  std::vector<int> lastEvent(n + 1, 0);             // slot -> last event number
  const int k = (int)q.size();
  int j = 0;
  for (int e = 1; e <= m; e++) {
    while (j < k && q[j].first < e) j++;
    if (j >= k) abort();                            // cannot happen
    const int slot = q[j].second;
    if (q[j].first == e) j++;
    const int prev = lastEvent[slot];
    replacementSeq[e - 1] = (prev == 0) ? slot : (n + prev);
    lastEvent[slot] = e;
  }
  return m;
}

int countReplacement(int n, int inputSeq[]) {
  checkN(n);
  checkValues(n, inputSeq);
  std::vector<int> slotLabel;
  if (!analyze(n, inputSeq, slotLabel)) return 0;

  std::vector<int> p;                               // spare labels minus n
  int survivors = 0;
  for (int i = 0; i < n; i++) {
    if (inputSeq[i] > n) p.push_back(inputSeq[i] - n);
    else survivors++;
  }
  if (p.empty()) return 1;                          // nothing ever broke
  std::sort(p.begin(), p.end());
  const int k = (int)p.size();
  long long ans = 1;
  int prev = 0;
  for (int i = 0; i < k; i++) {
    const long long gap = (long long)p[i] - prev - 1;   // free events in between
    ans = ans * modpow(k - i, gap) % MOD;
    prev = p[i];
  }
  if (survivors == 0) ans = ans * n % MOD;          // n rotations of the cycle
  return (int)ans;
}
