#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; ++tc) {
        int N, M, K;
        if (scanf("%d %d %d", &N, &M, &K) != 3) return 0;

        vector<pair<int, int> > e(K);
        for (int i = 0; i < K; ++i) {
            scanf("%d %d", &e[i].first, &e[i].second);
        }

        // sort by east city asc, then west city asc
        sort(e.begin(), e.end());

        // Fenwick tree over west coast cities 1..M
        vector<int> bit(M + 1, 0);
        long long ans = 0;
        long long inserted = 0;

        int i = 0;
        while (i < K) {
            int j = i;
            while (j < K && e[j].first == e[i].first) ++j;

            // query whole group first, so highways sharing the same east city
            // are never counted as crossing each other
            for (int t = i; t < j; ++t) {
                int w = e[t].second;
                int pref = 0;  // already inserted with west <= w
                for (int x = w; x > 0; x -= x & -x) pref += bit[x];
                ans += inserted - (long long)pref;
            }

            // then insert the whole group
            for (int t = i; t < j; ++t) {
                for (int x = e[t].second; x <= M; x += x & -x) ++bit[x];
            }

            inserted += (long long)(j - i);
            i = j;
        }

        printf("Test case %d: %lld\n", tc, ans);
    }
    return 0;
}
