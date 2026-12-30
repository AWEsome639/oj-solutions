// bzoj-P1642 [Usaco2007 Nov] Milking Time
// Choose non-overlapping milking intervals with a resting gap R between them,
// maximize total production. After interval j ends at E_j, the next interval i
// can start only if S_i >= E_j + R.
// Sort by end time; dp[i] = P_i + max(dp[j]) over j with E_j + R <= S_i.
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

struct Interval {
    int s, e, p;
};

int main() {
    int N, M, R;
    if (scanf("%d %d %d", &N, &M, &R) != 3) return 0;

    vector<Interval> a(M);
    for (int i = 0; i < M; ++i) {
        scanf("%d %d %d", &a[i].s, &a[i].e, &a[i].p);
    }

    sort(a.begin(), a.end(), [](const Interval& x, const Interval& y) {
        return x.e < y.e;
    });

    vector<long long> dp(M, 0);
    long long ans = 0;

    for (int i = 0; i < M; ++i) {
        long long bestPre = 0;
        for (int j = 0; j < i; ++j) {
            if (a[j].e + R <= a[i].s && dp[j] > bestPre) {
                bestPre = dp[j];
            }
        }
        dp[i] = a[i].p + bestPre;
        if (dp[i] > ans) ans = dp[i];
    }

    printf("%lld\n", ans);
    return 0;
}
