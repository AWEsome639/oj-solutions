#include <bits/stdc++.h>
using namespace std;
using T = uint64_t;
const int SZ = 1 << 18;
struct LazySeg {
	T sum[2 * SZ], lazy[2 * SZ], num_active[2 * SZ];
	LazySeg() {
		for (int i = 0; i < SZ; ++i) num_active[SZ + i] = 1;
		for (int i = SZ - 1; i > 0; --i)
			num_active[i] = num_active[2 * i] + num_active[2 * i + 1];
	}
	void push(int ind, int L, int R) {
		sum[ind] += num_active[ind] * lazy[ind];
		if (L != R) {
			lazy[2 * ind] += lazy[ind];
			lazy[2 * ind + 1] += lazy[ind];
		}
		lazy[ind] = 0;
	}
	void pull(int ind) {
		sum[ind] = sum[2 * ind] + sum[2 * ind + 1];
		num_active[ind] = num_active[2 * ind] + num_active[2 * ind + 1];
	}
	void increment(int lo, int hi, int val, int ind = 1, int L = 0, int R = SZ - 1) {
		push(ind, L, R);
		if (hi < L || R < lo) return;
		if (lo <= L && R <= hi) { lazy[ind] = val; push(ind, L, R); return; }
		int M = (L + R) / 2;
		increment(lo, hi, val, 2 * ind, L, M);
		increment(lo, hi, val, 2 * ind + 1, M + 1, R);
		pull(ind);
	}
	T query(int lo, int hi, int ind = 1, int L = 0, int R = SZ - 1) {
		push(ind, L, R);
		if (lo > R || L > hi) return 0;
		if (lo <= L && R <= hi) return sum[ind];
		int M = (L + R) / 2;
		return query(lo, hi, 2 * ind, L, M) + query(lo, hi, 2 * ind + 1, M + 1, R);
	}
	void deactivate(int pos, int ind = 1, int L = 0, int R = SZ - 1) {
		push(ind, L, R);
		if (pos > R || L > pos) return;
		if (pos <= L && R <= pos) { sum[ind] = num_active[ind] = 0; return; }
		int M = (L + R) / 2;
		deactivate(pos, 2 * ind, L, M);
		deactivate(pos, 2 * ind + 1, M + 1, R);
		pull(ind);
	}
} Seg;
int main() {
	ios::sync_with_stdio(0); cin.tie(0);
	int N; cin >> N;
	vector<int> B(N);
	for (int &b : B) cin >> b;
	vector<int> last(N + 1, -1), prev_oc(N);
	int64_t ans = 0;
	for (int r = 0; r < N; ++r) {
		int &last_oc = last[B[r]];
		ans += Seg.query(last_oc + 1, SZ - 1);
		if (last_oc != -1) {
			Seg.deactivate(last_oc);
			Seg.increment(prev_oc[last_oc], last_oc - 1, -1);
		}
		Seg.increment(last_oc, r - 1, 1);
		prev_oc[r] = last_oc;
		last_oc = r;
	}
	cout << ans << "\n";
	return 0;
}
// Time: O(N log N), Memory: O(N)
