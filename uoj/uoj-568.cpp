// UOJ #568 【IOI2020】Mushrooms (interactive, official stub.cpp grader)
//
// Primitive: with c known mushrooms of ONE species t as separators,
//   [u0, s0, u1, s1, ..., u_{c-1}, s_{c-1}]
// returns r = [u0 != t] + 2*#{i>=1 : u_i != t}; parity gives u0 (one new
// known), the even part gives the exact number of "opposite" mushrooms in
// the block.  So one query settles c unknowns and yields 1 new known.
//
// Growing one known per query is the bottleneck in balanced data, so the
// growth phase uses pairs [s0,p,s1,q] -> 2 fresh individuals per query
// (r = 2*[p != t] + [q != t], 4 values for 4 cases).
#include "mushrooms.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <vector>

using std::size_t;
using std::vector;

int count_mushrooms(int n) {
	if (n <= 0) return 0;
	if (n == 1) return 1;

	vector<int> sa, sb;   // mushrooms known to be A / B  (0 is A)
	sa.reserve((size_t)n + 1);
	sb.reserve((size_t)n + 1);
	sa.push_back(0);
	long long answer = 1;
	int ptr = 1;

	// balanced worst case: one fresh known of the used species per query
	const int target = std::max(2, (int)(0.60 * std::sqrt((double)n)));

	while (ptr < n) {
		const size_t ka = sa.size(), kb = sb.size();
		if ((int)std::max(ka, kb) >= target) break;

		if (ptr + 1 < n && ka >= 2) {          // pair query, separators = A
			const int p = ptr, q = ptr + 1;
			const int r = use_machine(vector<int>{sa[0], p, sa[1], q});
			const int bp = r >> 1, bq = r & 1;
			if (bp) sb.push_back(p); else { sa.push_back(p); ++answer; }
			if (bq) sb.push_back(q); else { sa.push_back(q); ++answer; }
			ptr += 2;
			continue;
		}
		if (ptr + 1 < n && kb >= 2) {          // pair query, separators = B
			const int p = ptr, q = ptr + 1;
			const int r = use_machine(vector<int>{sb[0], p, sb[1], q});
			const int ap = r >> 1, aq = r & 1;
			if (ap) { sa.push_back(p); ++answer; } else sb.push_back(p);
			if (aq) { sa.push_back(q); ++answer; } else sb.push_back(q);
			ptr += 2;
			continue;
		}
		{                                       // too few separators
			const int r = use_machine(vector<int>{0, ptr});
			if (r) sb.push_back(ptr); else { sa.push_back(ptr); ++answer; }
			++ptr;
		}
	}

	while (ptr < n) {
		const bool use_a = sa.size() >= sb.size();
		const vector<int>& sep = use_a ? sa : sb;
		const int c = (int)std::min((size_t)(n - ptr), sep.size());
		vector<int> q;
		q.reserve((size_t)(2 * c));
		for (int i = 0; i < c; ++i) {
			q.push_back(ptr + i);
			q.push_back(sep[i]);
		}
		const int r = use_machine(q);
		const int first = r & 1;                 // [u0 is the opposite species]
		const int rest = (r - first) / 2;        // #{i>=1 : u_i opposite}
		if (use_a) {
			answer += c - (first + rest);
			if (first) sb.push_back(ptr); else sa.push_back(ptr);
		} else {
			answer += first + rest;
			if (first) sa.push_back(ptr); else sb.push_back(ptr);
		}
		ptr += c;
	}
	return (int)answer;
}
