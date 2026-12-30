// bzoj-P1637 [Usaco2007 Mar] Balanced Lineup
// Longest balanced segment: equal count of group 0 and group 1.
// Sort by coordinate, prefix sum (group1 +1, group0 -1); equal prefix sums
// bracket a balanced segment. Keep the first index where each sum appears.
#include <cstdio>
#include <vector>
#include <algorithm>
#include <unordered_map>
using namespace std;

struct Cow {
    int g;
    long long x;
};

int main() {
    int N;
    scanf("%d", &N);
    vector<Cow> a(N);
    for (int i = 0; i < N; ++i) {
        scanf("%d %lld", &a[i].g, &a[i].x);
    }
    sort(a.begin(), a.end(), [](const Cow &p, const Cow &q) { return p.x < q.x; });

    unordered_map<int, int> first;
    first[0] = 0;
    int pref = 0;
    long long ans = 0;

    for (int i = 1; i <= N; ++i) {
        pref += (a[i - 1].g == 1 ? 1 : -1);
        auto it = first.find(pref);
        if (it != first.end()) {
            int k = it->second;
            if (k < i) ans = max(ans, a[i - 1].x - a[k].x);
        } else {
            first[pref] = i;
        }
    }

    printf("%lld\n", ans);
    return 0;
}
