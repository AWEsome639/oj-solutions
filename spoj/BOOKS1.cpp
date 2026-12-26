#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    while (N--) {
        int m, k;
        scanf("%d %d", &m, &k);
        vector<ll> p(m);
        ll total = 0, mx = 0;
        for (int i = 0; i < m; i++) {
            scanf("%lld", &p[i]);
            total += p[i];
            if (p[i] > mx) mx = p[i];
        }
        ll lo = mx, hi = total, best = total;
        while (lo <= hi) {
            ll mid = (lo + hi) / 2;
            int parts = 1;
            ll cur = 0;
            for (int i = 0; i < m; i++) {
                if (cur + p[i] > mid) {
                    parts++;
                    cur = p[i];
                } else {
                    cur += p[i];
                }
            }
            if (parts <= k) {
                best = mid;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }
        // Greedy from the right to get lexicographically minimal parts
        vector<int> start(k);
        int idx = m - 1;
        for (int part = k - 1; part >= 0; part--) {
            ll s = p[idx];
            start[part] = idx;
            idx--;
            while (idx >= part) {
                if (s + p[idx] <= best) {
                    s += p[idx];
                    start[part] = idx;
                    idx--;
                } else break;
            }
        }
        // Output
        int ptr = 0;
        for (int part = 0; part < k; part++) {
            int end = (part + 1 < k) ? start[part + 1] : m;
            for (int j = start[part]; j < end; j++) {
                if (j > start[part]) printf(" ");
                printf("%lld", p[j]);
            }
            if (part + 1 < k) printf(" / ");
        }
        printf("\n");
    }
    return 0;
}
