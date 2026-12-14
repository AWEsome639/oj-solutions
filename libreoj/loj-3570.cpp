#include <bits/stdc++.h>
using namespace std;

int n;
vector<long long> L, R;
vector<int> jump;

bool overlap(int i, int j) {
    return L[i] <= R[j] && L[j] <= R[i];
}

int main() {
    scanf("%d", &n);
    L.assign(n + 2, 0);
    R.assign(n + 2, 0);
    for (int i = 1; i <= n; i++) scanf("%lld %lld", &L[i], &R[i]);

    jump.assign(n + 2, 0);
    set<pair<long long, int>> active;
    int left = 1;
    for (int right = 1; right <= n; right++) {
        active.insert({L[right], right});
        while (true) {
            auto it = active.find({L[right], right});
            bool bad = false;
            if (it != active.begin()) {
                auto pv = prev(it);
                if (overlap(pv->second, right)) bad = true;
            }
            auto nv = next(it);
            if (nv != active.end()) {
                if (overlap(right, nv->second)) bad = true;
            }
            if (!bad) break;
            jump[left] = right - 1;
            active.erase({L[left], left});
            left++;
        }
        jump[left] = right;
    }
    for (int i = left; i <= n; i++) if (jump[i] == 0) jump[i] = n;
    for (int i = 1; i <= n; i++) if (jump[i] == 0) jump[i] = i;

    int LOG = 20;
    vector<vector<int>> up(LOG, vector<int>(n + 2, n + 1));
    for (int i = 1; i <= n + 1; i++) up[0][i] = (i <= n ? jump[i] + 1 : n + 1);
    for (int j = 1; j < LOG; j++)
        for (int i = 1; i <= n + 1; i++)
            up[j][i] = up[j - 1][up[j - 1][i]];

    int q;
    scanf("%d", &q);
    while (q--) {
        int p, qq;
        scanf("%d %d", &p, &qq);
        int cur = p, ans = 0;
        for (int j = LOG - 1; j >= 0; j--) {
            if (up[j][cur] <= qq) {
                ans += (1 << j);
                cur = up[j][cur];
            }
        }
        ans++;
        printf("%d\n", ans);
    }
    return 0;
}
// Time: O(n log n + q log n), Memory: O(n log n)
