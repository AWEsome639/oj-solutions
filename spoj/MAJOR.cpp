#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        int n;
        scanf("%d", &n);
        vector<int> cnt(2001, 0);
        for (int i = 0; i < n; i++) {
            int x;
            scanf("%d", &x);
            cnt[x + 1000]++;
        }
        int ans = 2000;
        for (int v = -1000; v <= 1000; v++) {
            if (cnt[v + 1000] * 2 > n) { ans = v; break; }
        }
        if (ans == 2000) printf("NO\n");
        else printf("YES %d\n", ans);
    }
    return 0;
}
