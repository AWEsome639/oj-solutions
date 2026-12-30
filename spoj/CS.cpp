// SPOJ CS - Another Longest Common Subsequence Problem
// X up to 1e16, multiple test cases until EOF.
//
// Core idea (see report for proof sketch):
//   For fixed target LCS value L and fixed digit lengths (ell = |string(Y)|,
//   beta = |string(X-Y)|), sweep the columns of X from the units digit upward.
//   Column k chooses the digit a_k of Y (or "Y has ended"), which determines
//   the digit b_k of Z = X-Y together with the borrow.  A monotone matching
//   between string(Y) and string(Z) is tracked by a queue of "pending" digits:
//   at any cut at most one direction (A-ahead or B-ahead) is pending, and the
//   queue length is bounded by beta - L (each pending digit must be popped by
//   a distinct future digit of the longer string).  States:
//   (borrow, matched-pairs-so-far capped at L, direction, queue digits).
//   Feasibility of "exists Y with LCS >= L" is a reachability check; the
//   minimal Y is then found greedily digit by digit from the most significant
//   end, keeping only states that still lead to acceptance.

#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;

namespace cs {

int n;
int xd[40];
int L, ell, beta, Q, BASE;

static long long ipow(int b, int e) {
  long long r = 1;
  while (e-- > 0) r *= b;
  return r;
}

static inline int encodeS(int c, int pops, int dir, int packed) {
  return ((c * (L + 1) + pops) * 3 + dir) * BASE + packed;
}
static inline void decodeS(int id, int &c, int &pops, int &dir, int &packed) {
  packed = id % BASE;
  id /= BASE;
  dir = id % 3;
  id /= 3;
  pops = id % (L + 1);
  c = id / (L + 1);
}
static inline int packQ(const int *q, int len) {
  int p = 0;
  for (int i = 0; i < len; i++) p = p * 11 + (q[i] + 1);
  return p;
}
static inline int unpackQ(int packed, int *q) {
  int len = 0, tmp[8];
  while (packed > 0) {
    tmp[len++] = packed % 11 - 1;
    packed /= 11;
  }
  for (int i = 0; i < len; i++) q[i] = tmp[len - 1 - i];
  return len;
}

struct Succ {
  int dir, len, dp;
  int q[4];
};

// one LCS-matching transition; a = -1 means "Y has no digit at this column"
static inline int gen(int dir, const int *q, int len, bool aPres, int a,
                      bool bPres, int b, Succ *out) {
  int cnt = 0;
  if (!aPres && !bPres) {
    if (dir == 0) {
      out[cnt].dir = 0;
      out[cnt].len = 0;
      out[cnt].dp = 0;
      cnt++;
    }
    return cnt;
  }
  if (aPres && !bPres) return 0;
  if (!aPres && bPres) {
    if (dir == 2) return 0;  // B pending but A has ended: dead
    if (dir == 0) {
      out[cnt].dir = 0;
      out[cnt].len = 0;
      out[cnt].dp = 0;
      cnt++;
      return cnt;
    }
    if (b == q[0]) {  // forced pop (exchange argument)
      if (len == 1) {
        out[cnt].dir = 0;
        out[cnt].len = 0;
        out[cnt].dp = 1;
        cnt++;
      } else {
        out[cnt].dir = 1;
        out[cnt].len = len - 1;
        for (int i = 0; i < len - 1; i++) out[cnt].q[i] = q[i + 1];
        out[cnt].dp = 1;
        cnt++;
      }
    } else {
      out[cnt].dir = 1;
      out[cnt].len = len;
      for (int i = 0; i < len; i++) out[cnt].q[i] = q[i];
      out[cnt].dp = 0;
      cnt++;
    }
    return cnt;
  }
  if (dir == 0) {
    if (a == b) {  // forced match (exchange argument)
      out[cnt].dir = 0;
      out[cnt].len = 0;
      out[cnt].dp = 1;
      cnt++;
    } else {
      out[cnt].dir = 1;
      out[cnt].len = 1;
      out[cnt].q[0] = a;
      out[cnt].dp = 0;
      cnt++;
      out[cnt].dir = 2;
      out[cnt].len = 1;
      out[cnt].q[0] = b;
      out[cnt].dp = 0;
      cnt++;
      out[cnt].dir = 0;
      out[cnt].len = 0;
      out[cnt].dp = 0;
      cnt++;
    }
    return cnt;
  }
  if (dir == 1) {
    if (b == q[0]) {  // forced pop
      int nl = len - 1;
      if (nl == 0) {
        out[cnt].dir = 0;
        out[cnt].len = 0;
        out[cnt].dp = 1;
        cnt++;
      } else {
        out[cnt].dir = 1;
        out[cnt].len = nl;
        for (int i = 0; i < nl; i++) out[cnt].q[i] = q[i + 1];
        out[cnt].dp = 1;
        cnt++;
      }
      out[cnt].dir = 1;
      out[cnt].len = nl + 1;
      for (int i = 0; i < nl; i++) out[cnt].q[i] = q[i + 1];
      out[cnt].q[nl] = a;
      out[cnt].dp = 1;
      cnt++;
    } else {
      out[cnt].dir = 1;
      out[cnt].len = len;
      for (int i = 0; i < len; i++) out[cnt].q[i] = q[i];
      out[cnt].dp = 0;
      cnt++;
      out[cnt].dir = 1;
      out[cnt].len = len + 1;
      for (int i = 0; i < len; i++) out[cnt].q[i] = q[i];
      out[cnt].q[len] = a;
      out[cnt].dp = 0;
      cnt++;
    }
    return cnt;
  }
  // dir == 2
  if (a == q[0]) {  // forced pop
    int nl = len - 1;
    if (nl == 0) {
      out[cnt].dir = 0;
      out[cnt].len = 0;
      out[cnt].dp = 1;
      cnt++;
    } else {
      out[cnt].dir = 2;
      out[cnt].len = nl;
      for (int i = 0; i < nl; i++) out[cnt].q[i] = q[i + 1];
      out[cnt].dp = 1;
      cnt++;
    }
    out[cnt].dir = 2;
    out[cnt].len = nl + 1;
    for (int i = 0; i < nl; i++) out[cnt].q[i] = q[i + 1];
    out[cnt].q[nl] = b;
    out[cnt].dp = 1;
    cnt++;
  } else {
    out[cnt].dir = 2;
    out[cnt].len = len;
    for (int i = 0; i < len; i++) out[cnt].q[i] = q[i];
    out[cnt].dp = 0;
    cnt++;
    out[cnt].dir = 2;
    out[cnt].len = len + 1;
    for (int i = 0; i < len; i++) out[cnt].q[i] = q[i];
    out[cnt].q[len] = b;
    out[cnt].dp = 0;
    cnt++;
  }
  return cnt;
}

static inline void allowedA(int k, int &lo, int &hi) {
  if (k >= ell) {
    lo = -1;
    hi = -1;  // Y has no digit here
  } else if (k == ell - 1) {
    lo = (ell == 1 ? 0 : 1);
    hi = 9;
  } else {
    lo = 0;
    hi = 9;
  }
}

// successors of a state at column k with digit choice a
static int step(int k, int c, int pops, int dir, const int *q, int len, int a,
                int *out) {
  int av = (a < 0) ? 0 : a;
  int t = xd[k] - av - c;
  int b = ((t % 10) + 10) % 10;
  int nc = (t < 0) ? 1 : 0;
  bool bPres = (k < beta);
  if (bPres) {
    if (k == beta - 1 && b == 0) return 0;  // leading digit of Z must be nonzero
  } else {
    if (b != 0) return 0;  // Z must not extend to this column
  }
  Succ so[4];
  int m = gen(dir, q, len, a >= 0, a, bPres, b, so);
  int cnt = 0;
  int nk = k + 1;
  for (int i = 0; i < m; i++) {
    int npops = min(L, pops + so[i].dp);
    int dl = so[i].len;
    if (so[i].dir == 1) {
      if (dl > beta - L) continue;
      if (dl > beta - nk) continue;
      if (npops + (beta - nk) < L) continue;
    } else if (so[i].dir == 2) {
      if (dl > ell - L) continue;
      if (dl > ell - nk) continue;
      if (npops + (ell - nk) < L) continue;
    } else {
      int fut = min(ell, beta) - nk;
      if (fut < 0) fut = 0;
      if (npops + fut < L) continue;
    }
    out[cnt++] = encodeS(nc, npops, so[i].dir, packQ(so[i].q, dl));
  }
  return cnt;
}

static bool isAcc(int id) {
  int c, pops, dir, packed;
  decodeS(id, c, pops, dir, packed);
  return c == 0 && dir == 0 && pops >= L;
}

static u64 ipow10(int e) {
  u64 r = 1;
  while (e-- > 0) r *= 10;
  return r;
}

// Runs the DP for (L, ell, beta).  If doGreedy, computes the minimal Y (if
// feasible) into *outY.  Returns feasibility (some accepting state reachable).
static bool runCase(int Lv, int el, int be, u64 *outY, bool doGreedy) {
  L = Lv;
  ell = el;
  beta = be;
  Q = beta - L;
  if (Q < 0) Q = 0;
  if (Q > 4) return false;  // never happens when L >= n-2 (proved range)
  BASE = (int)ipow(11, Q);
  int S = 2 * (L + 1) * 3 * BASE;

  vector<vector<int>> R(n + 1);
  vector<char> mark(S);
  R[0].push_back(encodeS(0, 0, 0, 0));
  for (int k = 0; k < n; k++) {
    fill(mark.begin(), mark.end(), 0);
    int lo, hi;
    for (int id : R[k]) {
      int c, pops, dir, packed;
      decodeS(id, c, pops, dir, packed);
      int q[4];
      int len = unpackQ(packed, q);
      allowedA(k, lo, hi);
      int out[4];
      for (int a = lo; a <= hi; a++) {
        int m = step(k, c, pops, dir, q, len, a, out);
        for (int i = 0; i < m; i++) {
          if (!mark[out[i]]) {
            mark[out[i]] = 1;
            R[k + 1].push_back(out[i]);
          }
        }
      }
    }
  }
  bool anyAcc = false;
  for (int id : R[n])
    if (isAcc(id)) anyAcc = true;
  if (!anyAcc || !doGreedy) return anyAcc;

  // greedy: choose digits from the most significant column, smallest first
  vector<char> goodNext(S, 0), goodCur(S, 0);
  for (int id : R[n])
    if (isAcc(id)) goodNext[id] = 1;
  int chosen[40];
  for (int k = n - 1; k >= 0; k--) {
    int lo, hi;
    allowedA(k, lo, hi);
    bool ok = false;
    for (int a = lo; a <= hi && !ok; a++) {
      fill(goodCur.begin(), goodCur.end(), 0);
      bool found = false;
      for (int id : R[k]) {
        int c, pops, dir, packed;
        decodeS(id, c, pops, dir, packed);
        int q[4];
        int len = unpackQ(packed, q);
        int out[4];
        int m = step(k, c, pops, dir, q, len, a, out);
        for (int i = 0; i < m; i++) {
          if (goodNext[out[i]]) {
            goodCur[id] = 1;
            found = true;
            break;
          }
        }
      }
      if (found) {
        ok = true;
        chosen[k] = a;
        goodNext.swap(goodCur);
      }
    }
    if (!ok) return false;
  }
  u64 Y = 0;
  for (int k = n - 1; k >= 0; k--) {
    Y = Y * 10;
    if (chosen[k] > 0) Y += (u64)chosen[k];
  }
  // sanity checks
  if (ell >= 2 && Y < ipow10(ell - 1)) return false;
  if (Y > 0) {
    int cnt = 0;
    for (u64 t = Y; t; t /= 10) cnt++;
    if (cnt != ell) return false;
  }
  if (outY) *outY = Y;
  return true;
}

u64 solve(u64 X) {
  if (X == 0) return 0;
  n = 0;
  for (u64 t = X; t; t /= 10) xd[n++] = (int)(t % 10);

  // 1) find M = max LCS over all Y <= X
  int M = -1;
  for (int Lv = n; Lv >= 1; Lv--) {
    bool any = false;
    for (int el = max(1, Lv); el <= n && !any; el++)
      for (int be = el; be <= n && !any; be++)
        if (runCase(Lv, el, be, nullptr, false)) any = true;
    if (any) {
      M = Lv;
      break;
    }
  }
  if (M < 0) return 0;  // M == 0: every Y gives LCS 0, minimum is Y = 0
  bool has0 = false;
  for (int k = 0; k < n; k++)
    if (xd[k] == 0) has0 = true;
  if (M <= 1 && has0) return 0;  // string(Y)="0" is a subsequence of string(X)
  // 2) minimal Y with LCS >= M
  for (int el = max(1, M); el <= n; el++) {
    bool found = false;
    u64 best = 0;
    for (int be = el; be <= n; be++) {
      u64 y;
      if (runCase(M, el, be, &y, true)) {
        if (!found || y < best) {
          found = true;
          best = y;
        }
      }
    }
    if (found) return best;
  }
  return 0;  // unreachable
}

}  // namespace cs

int main() {
  u64 X;
  while (scanf("%llu", &X) == 1) printf("%llu\n", cs::solve(X));
  return 0;
}
