#include <bits/stdc++.h>
using namespace std;

int main() {
    freopen("club.in", "r", stdin);
    freopen("club.out", "w", stdout);
    int t; if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        int n; scanf("%d", &n);
        vector<array<long long, 3>> a(n);
        vector<int> best(n);
        vector<long long> bestVal(n), otherVal(n);
        vector<int> otherDept(n);
        long long base = 0;
        int cnt[3] = {0, 0, 0};
        for (int i = 0; i < n; i++) {
            scanf("%lld %lld %lld", &a[i][0], &a[i][1], &a[i][2]);
            int b = 0;
            for (int d = 1; d < 3; d++) if (a[i][d] > a[i][b]) b = d;
            best[i] = b;
            bestVal[i] = a[i][b];
            int o = (b == 0 ? 1 : 0);
            for (int d = 0; d < 3; d++) if (d != b && a[i][d] > a[i][o]) o = d;
            otherDept[i] = o;
            otherVal[i] = a[i][o];
            base += bestVal[i];
            cnt[b]++;
        }
        int cap = n / 2;
        int g = -1;
        for (int d = 0; d < 3; d++) if (cnt[d] > cap) g = d;
        if (g == -1) {
            printf("%lld\n", base);
            continue;
        }
        int need = cnt[g] - cap;
        vector<pair<long long, int>> cand;
        for (int i = 0; i < n; i++) {
            if (best[i] == g) cand.push_back({bestVal[i] - otherVal[i], i});
        }
        sort(cand.begin(), cand.end());
        int rem[3] = {cap, cap, cap};
        rem[g] = 0;
        long long loss = 0;
        for (int k = 0; k < need; k++) {
            int i = cand[k].second;
            int o = otherDept[i];
            if (rem[o] == 0) {
                for (int d = 0; d < 3; d++) if (d != g && rem[d] > 0) { o = d; break; }
            }
            rem[o]--;
            loss += bestVal[i] - otherVal[i];
        }
        printf("%lld\n", base - loss);
    }
    return 0;
}
// Time: O(n log n), Memory: O(n)
