#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; ++tc) {
        int need, F;
        scanf("%d %d", &need, &F);
        vector<int> a(F);
        for (int i = 0; i < F; ++i) scanf("%d", &a[i]);
        sort(a.begin(), a.end(), greater<int>());
        long long sum = 0;
        int cnt = 0;
        while (cnt < F && sum < need) { sum += a[cnt]; ++cnt; }
        printf("Scenario #%d:\n", tc);
        if (sum >= need) printf("%d\n\n", cnt);
        else printf("impossible\n\n");
    }
    return 0;
}
