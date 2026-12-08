// UOJ #231. 【IOI2015】Teams  ---  function-style (no main; grader supplies it)
//
// Model (verified against exhaustive bipartite matching, 30000 random cases):
//   sort K ascending. Greedy: for each project of size k, among students with
//   A[i] <= k <= B[i] not yet used, take the k with SMALLEST B (classic
//   exchange argument: an interval with the smallest right end is the least
//   flexible later one, swapping it in never hurts).
//
// Data structures (per query cost O(M log N), never touches single students):
//   * persistent segment tree over B: roots[a] = histogram of B for A <= a.
//   * lazy segment tree over B for "consumed" counts. A node is either
//     materialised (has children) or "sealed": consumed[range] == pSum[sealNode].
//     Sealing a range to version k consumes *all* students that version k has
//     there, in O(log N) instead of O(k).
//
// At step k: live = (#A<=k, B>=k) - (consumed in [k,N])  [positions < k are
// dead forever because k only grows]. The k-th smallest live position p is
// found by order statistics; everything live below p is sealed, one student is
// taken at p. If fewer than k live -> 0.

#include "teams.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>

using std::vector;

static const int STEP_MUL = 21;   // ceil(log2(5e5)) + slack

/* ---------------- persistent segment tree over B (versions by A) ------------- */
static vector<int> pLc, pRc, pSum;
static vector<int> roots;
static int Nval = 0;

static inline int pNew(int lc, int rc, int sum) {
	pLc.push_back(lc); pRc.push_back(rc); pSum.push_back(sum);
	return (int)pSum.size() - 1;
}

static int pInsert(int prev, int l, int r, int pos) {
	if (l == r) return pNew(0, 0, pSum[prev] + 1);
	int mid = (l + r) >> 1, nl, nr;
	if (pos <= mid) { nl = pInsert(pLc[prev], l, mid, pos); nr = pRc[prev]; }
	else            { nl = pLc[prev]; nr = pInsert(pRc[prev], mid + 1, r, pos); }
	return pNew(nl, nr, pSum[prev] + 1);
}

/* ---------------- lazy "consumed" tree over B ------------------------------- */
// node 0 is the canonical empty node (seal 0 -> pSum 0 -> consumed 0)
static vector<int> lLc, lRc, lSeal, lUsed;

static inline int newNode(int seal, int used) {
	lLc.push_back(0); lRc.push_back(0); lSeal.push_back(seal); lUsed.push_back(used);
	return (int)lUsed.size() - 1;
}

// child info without materialising; x==0 / absent child is derived from the seal
static inline void getKid(int x, int pcur, int dir,
                          int &cx, int &cused, int &cpcur) {
	if (x) {
		int c = dir ? lRc[x] : lLc[x];
		if (c) { cx = c; cused = lUsed[c]; }
		else   { cx = 0; cused = pSum[dir ? pRc[lSeal[x]] : pLc[lSeal[x]]]; }
	} else { cx = 0; cused = 0; }
	cpcur = dir ? pRc[pcur] : pLc[pcur];
}

static long long availRange(int x, int pcur, int l, int r, int ql, int qr) {
	if (ql > r || qr < l) return 0;
	if (ql <= l && r <= qr) return (long long)pSum[pcur] - (x ? lUsed[x] : 0);
	int mid = (l + r) >> 1;
	int xl, ul, pl, xr, ur, pr;
	getKid(x, pcur, 0, xl, ul, pl);
	getKid(x, pcur, 1, xr, ur, pr);
	return availRange(xl, pl, l, mid, ql, qr) + availRange(xr, pr, mid + 1, r, ql, qr);
}

// position of the X-th live student (1-based rank in B order)
static int kthPos(int x, int pcur, int l, int r, long long X) {
	while (l < r) {
		int mid = (l + r) >> 1;
		int xl, ul, pl, xr, ur, pr;
		getKid(x, pcur, 0, xl, ul, pl);
		getKid(x, pcur, 1, xr, ur, pr);
		long long la = (long long)pSum[pl] - ul;
		if (X <= la) { x = xl; pcur = pl; r = mid; }
		else         { X -= la; x = xr; pcur = pr; l = mid + 1; }
	}
	return l;
}

// consumed[ql..qr] := version pcur (i.e. every student with A <= k there)
static int sealRange(int x, int pcur, int l, int r, int ql, int qr) {
	if (ql > r || qr < l) return x;
	if (ql <= l && r <= qr) return newNode(pcur, pSum[pcur]);
	if (!x) x = newNode(0, 0);
	if (!lLc[x] && !lRc[x]) {
		int s = lSeal[x];
		int a = newNode(pLc[s], pSum[pLc[s]]);
		int b = newNode(pRc[s], pSum[pRc[s]]);
		lLc[x] = a; lRc[x] = b; lSeal[x] = -1;
	}
	int mid = (l + r) >> 1;
	lLc[x] = sealRange(lLc[x], pLc[pcur], l, mid, ql, qr);
	lRc[x] = sealRange(lRc[x], pRc[pcur], mid + 1, r, ql, qr);
	lUsed[x] = lUsed[lLc[x]] + lUsed[lRc[x]];
	return x;
}

static int pointAdd(int x, int pcur, int l, int r, int pos, int delta) {
	if (!x) x = newNode(0, 0);
	if (l == r) { lUsed[x] += delta; return x; }
	if (!lLc[x] && !lRc[x]) {
		int s = lSeal[x];
		int a = newNode(pLc[s], pSum[pLc[s]]);
		int b = newNode(pRc[s], pSum[pRc[s]]);
		lLc[x] = a; lRc[x] = b; lSeal[x] = -1;
	}
	int mid = (l + r) >> 1;
	if (pos <= mid) lLc[x] = pointAdd(lLc[x], pLc[pcur], l, mid, pos, delta);
	else            lRc[x] = pointAdd(lRc[x], pRc[pcur], mid + 1, r, pos, delta);
	lUsed[x] = lUsed[lLc[x]] + lUsed[lRc[x]];
	return x;
}

/* ---------------- required interface ---------------------------------------- */
void init(int N, int A[], int B[]) {
	Nval = N;
	pLc.clear(); pRc.clear(); pSum.clear();
	pLc.push_back(0); pRc.push_back(0); pSum.push_back(0);
	pLc.reserve((size_t)(N + 5) * STEP_MUL);
	pRc.reserve((size_t)(N + 5) * STEP_MUL);
	pSum.reserve((size_t)(N + 5) * STEP_MUL);

	roots.assign(N + 1, 0);

	// counting-sort students by A so versions come out in order
	vector<int> head(N + 2, -1), nxt(N + 1, -1);
	for (int i = N - 1; i >= 0; --i) { nxt[i] = head[A[i]]; head[A[i]] = i; }
	for (int a = 1; a <= N; ++a) {
		int rt = roots[a - 1];
		for (int i = head[a]; i != -1; i = nxt[i]) rt = pInsert(rt, 1, N, B[i]);
		roots[a] = rt;
	}

	lLc.clear(); lRc.clear(); lSeal.clear(); lUsed.clear();
	lLc.push_back(0); lRc.push_back(0); lSeal.push_back(0); lUsed.push_back(0);
}

static vector<int> ksBuf;

int can(int M, int K[]) {
	if (M <= 0) return 1;
	for (int i = 0; i < M; ++i) if (K[i] < 1 || K[i] > Nval) return 0;
	ksBuf.assign(K, K + M);
	std::sort(ksBuf.begin(), ksBuf.end());

	lLc.clear(); lRc.clear(); lSeal.clear(); lUsed.clear();
	lLc.push_back(0); lRc.push_back(0); lSeal.push_back(0); lUsed.push_back(0);
	int lRoot = 0;
	long long totalUsed = 0;

	for (int i = 0; i < M; ++i) {
		int k = ksBuf[i];
		if (totalUsed + k > (long long)Nval) return 0;
		int rt = roots[k];
		long long below = (k > 1) ? availRange(lRoot, rt, 1, Nval, 1, k - 1) : 0;
		long long live = (long long)pSum[rt] - totalUsed - below;
		if (live < (long long)k) return 0;
		int p = kthPos(lRoot, rt, 1, Nval, below + k);
		if (k <= p - 1) lRoot = sealRange(lRoot, rt, 1, Nval, k, p - 1);
		lRoot = pointAdd(lRoot, rt, 1, Nval, p, 1);
		totalUsed += k;
	}
	return 1;
}
