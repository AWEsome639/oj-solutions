#include <bits/stdc++.h>
using namespace std;
typedef unsigned int u32;
typedef unsigned long long u64;

int n, m;
vector<u64> a, pref;

struct Q { int d, p1, p2; };
vector<Q> qs;
vector<u32> ans;

int main() {
    scanf("%d", &n);
    a.assign(n + 2, 0);
    pref.assign(n + 2, 0);
    for (int i = 1; i <= n; i++) {
        scanf("%llu", &a[i]);
        pref[i] = pref[i - 1] + a[i];
    }
    scanf("%d", &m);
    qs.resize(m);
    ans.resize(m, 0);
    map<int, vector<int>> byD;
    for (int q = 0; q < m; q++) {
        int d, p1, p2;
        scanf("%d %d %d", &d, &p1, &p2);
        qs[q] = {d, p1, p2};
        byD[d].push_back(q);
    }

    vector<u64> S(n + 2, 0);
    for (auto &kv : byD) {
        int d = kv.first;
        // stride-d suffix sums: S[pos] = a[pos] + a[pos+d] + ...
        for (int pos = n; pos >= 1; pos--) {
            S[pos] = a[pos] + (pos + d <= n ? S[pos + d] : 0);
        }
        for (int q : kv.second) {
            int p1 = qs[q].p1, p2 = qs[q].p2;
            u64 acc = 0;
            for (int j = 0; j < d; j++) {
                int cpos = p1 + j;
                u64 C = S[cpos];
                int nxt = cpos + d * d;
                if (nxt <= n) C -= S[nxt];
                int l = p2 + d * j;
                u64 R = pref[l + d - 1] - pref[l - 1];
                acc += (u64)(u32)C * (u32)R;
            }
            ans[q] = (u32)(acc & 0xFFFFFFFFULL);
        }
    }

    for (int q = 0; q < m; q++) printf("%u\n", ans[q]);
    return 0;
}
// Time: O(n * distinct(d) + m*d), Memory: O(n+m)
