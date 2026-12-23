#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n, u;
        scanf("%d %d", &n, &u);
        vector<long long> diff(n + 1, 0);
        for (int i = 0; i < u; ++i) {
            int l, r, val;
            scanf("%d %d %d", &l, &r, &val);
            diff[l] += val;
            if (r + 1 < n) diff[r + 1] -= val;
        }
        vector<long long> arr(n, 0);
        long long cur = 0;
        for (int i = 0; i < n; ++i) { cur += diff[i]; arr[i] = cur; }
        int q;
        scanf("%d", &q);
        while (q--) {
            int idx;
            scanf("%d", &idx);
            printf("%lld\n", arr[idx]);
        }
    }
    return 0;
}
