// bzoj-P2697  Stunt Flying  (also known as Luogu P3918 [National Training Team])
// ---------------------------------------------------------------------------
// Statement (Hydro bzoj-P2697):
//   A flight lasts N unit times, one stunt per unit time, K kinds of stunts,
//   kind i has excitement C_i. Repeating the same stunt makes passengers bored:
//   the value of a performance equals (time since the previous performance of
//   the same kind) * C_i, and the very first performance of a kind is worth 0.
//   Maximise the total value.  1 <= N <= 1000, 1 <= K <= 300, 0 <= C_i <= 1000.
// ---------------------------------------------------------------------------
// Key observation:
//   If kind i is performed at times t_1 < t_2 < ... < t_m, its total value is
//       sum_{j>=2} (t_j - t_{j-1}) * C_i = (t_m - t_1) * C_i,
//   i.e. only the first and the last performance matter, every performance in
//   between is free.  Two kinds cannot share a slot, so a kind that is used
//   "for value" consumes 2 distinct slots as its two end points.
//   To maximise sum C_i * span_i with distinct end points, sort C descending and
//   give the largest coefficient the widest still-available span: (1,N), (2,N-1),
//   (3,N-2), ...  (exchange argument / rearrangement inequality).
//   Hence with T = min(K, N/2) pairs:
//       answer = sum_{t=1..T} C_sorted_desc[t] * (N - 2t + 1)
//   All C_i >= 0, so taking the maximal T is never worse.
// ---------------------------------------------------------------------------
// Category: pure sorting + a linear sweep, fully sequential memory access,
// i.e. compute-bound.  The judge projection for this category is local * 3.
// Build: g++ -O2 -std=c++14 -Wall -Wextra
// I/O: scanf + one printf (no hand written fread).
// ---------------------------------------------------------------------------
#include <cstdio>
#include <algorithm>
#include <functional>
using namespace std;

int c[305];

int main() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    for (int i = 0; i < k; i++) scanf("%d", &c[i]);
    sort(c, c + k, greater<int>());          // largest coefficient first
    int pairs = n / 2;                       // at most floor(N/2) disjoint pairs
    if (pairs > k) pairs = k;
    long long ans = 0;
    for (int t = 1; t <= pairs; t++) {
        long long span = n - 2LL * t + 1;     // (t, N-t+1) in 1-based slots
        ans += (long long)c[t - 1] * span;
    }
    printf("%lld\n", ans);
    return 0;
}
