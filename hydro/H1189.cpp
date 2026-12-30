// bzoj-P1639 [Usaco2007 Mar] Monthly Expense
// Split N daily expenses into M consecutive segments; minimize the max segment sum.
// Binary search the answer; greedy scan packs days into a segment until it exceeds
// the candidate cap, then opens a new segment.
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;

    vector<long long> a(N);
    long long lo = 0, hi = 0;
    for (int i = 0; i < N; ++i) {
        scanf("%lld", &a[i]);
        lo = max(lo, a[i]);
        hi += a[i];
    }

    auto check = [&](long long cap) -> bool {
        int seg = 1;
        long long cur = 0;
        for (int i = 0; i < N; ++i) {
            if (cur + a[i] > cap) {
                ++seg;
                cur = a[i];
            } else {
                cur += a[i];
            }
        }
        return seg <= M;
    };

    while (lo < hi) {
        long long mid = (lo + hi) / 2;
        if (check(mid)) hi = mid;
        else lo = mid + 1;
    }

    printf("%lld\n", lo);
    return 0;
}
