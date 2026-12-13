#include <bits/stdc++.h>
using namespace std;

struct Item { int c; long long a, b; };
struct Query { long long m, B; int k, id; };

int main() {
    int n;
    scanf("%d", &n);
    vector<Item> it(n);
    for (int i = 0; i < n; i++) scanf("%d %lld %lld", &it[i].c, &it[i].a, &it[i].b);
    int p;
    scanf("%d", &p);
    vector<Query> qs(p);
    for (int i = 0; i < p; i++) {
        long long m, s; int k;
        scanf("%lld %d %lld", &m, &k, &s);
        qs[i] = {m, m + s, k, i};
    }
    sort(it.begin(), it.end(), [](const Item &x, const Item &y) { return x.a < y.a; });
    sort(qs.begin(), qs.end(), [](const Query &x, const Query &y) { return x.m < y.m; });

    const int K = 100000;
    const long long INF = (long long)4e18;
    vector<long long> dp(K + 1, 0);
    dp[0] = INF;

    vector<char> ans(p);
    int ptr = 0;
    for (const Query &q : qs) {
        while (ptr < n && it[ptr].a <= q.m) {
            int c = it[ptr].c;
            long long b = it[ptr].b;
            for (int j = K; j >= c; j--) {
                if (dp[j - c] == 0) continue;
                long long v = min(dp[j - c], b);
                if (v > dp[j]) dp[j] = v;
            }
            ptr++;
        }
        ans[q.id] = (q.k <= K && dp[q.k] > q.B) ? 'T' : 'N';
    }
    for (int i = 0; i < p; i++) printf(ans[i] == 'T' ? "TAK\n" : "NIE\n");
    return 0;
}
// Time: O(n*K + p log p), Memory: O(K + p)
