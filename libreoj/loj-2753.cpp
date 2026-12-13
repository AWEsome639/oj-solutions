#include <bits/stdc++.h>

/* Apple clang (libc++) has no bitset::_Find_next (a libstdc++ extension).
   Judge uses GCC so the original works there; provide a portable fallback
   so we can at least compile+verify locally. */
template <size_t W>
static inline long myFindNext(const std::bitset<W>& b, long cur) {
    for (long i = cur + 1; i < (long)W; ++i) if (b[(size_t)i]) return i;
    return (long)W;
}

using namespace std;
const int N = 505, M = 55;
int h[N];
bitset<N * M> f, tmp;
int main() {
	int n;
	scanf("%d", &n);
	for (int i = 1; i <= n; ++i) scanf("%d", &h[i]);
	sort(h + 1, h + n + 1);
	f[0] = 1;
	for (int i = 1; i <= n - 2; ++i) {
		tmp = f;
		for (int j = i + 1; j < n; ++j) {
			if (h[j] != h[j - 1]) tmp |= f << (h[j] - h[i]);
		}
		f = tmp;
	}
	bool first = true;
	for (int i = 0; i < N * M; i = myFindNext(f, i)) {
		if (!first) putchar(' ');
		printf("%d", i);
		first = false;
	}
	putchar('\n');
	return 0;
}
// Time: O(N^2 * N*M / w), Memory: O(N*M)
