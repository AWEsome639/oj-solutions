#include <bits/stdc++.h>
using namespace std;

static const int MAXV = 100005;

int main() {
    int N, Q;
    if (scanf("%d %d", &N, &Q) != 2) return 0;

    static int a[100005];
    static long long cnt[MAXV];
    long long total = 0;

    for (int i = 1; i <= N; ++i) {
        scanf("%d", &a[i]);
        int v = a[i];
        total += cnt[v];
        cnt[v]++;
    }

    while (Q--) {
        int type;
        scanf("%d", &type);
        if (type == 1) {
            int i, k;
            scanf("%d %d", &i, &k);
            int old = a[i];
            if (old == k) continue;
            // remove old: remaining count cnt[old]-1, pairs lost = remaining count
            cnt[old]--;
            total -= cnt[old];
            // add k: new count cnt[k]+1, new pairs = old count
            cnt[k]++;
            total += cnt[k] - 1;
            a[i] = k;
        } else {
            int i;
            scanf("%d", &i);
            int v = a[i];
            long long ans = total - (cnt[v] - 1);
            printf("%lld\n", ans);
        }
    }
    return 0;
}
