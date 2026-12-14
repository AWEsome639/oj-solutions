#include <bits/stdc++.h>
using namespace std;

const int B = 320;

int main() {
    int n, c, m;
    scanf("%d %d %d", &n, &c, &m);
    vector<int> a(n + 1);
    vector<vector<int>> pos(c + 1);
    for (int i = 1; i <= n; ++i) {
        scanf("%d", &a[i]);
        pos[a[i]].push_back(i);
    }

    int nb = (n + B - 1) / B;
    vector<vector<int>> pre(nb, vector<int>(nb, 0));
    vector<int> cnt(c + 1, 0), even(c + 1, 0);

    for (int x = 0; x < nb; ++x) {
        fill(cnt.begin(), cnt.end(), 0);
        int ev = 0;
        for (int y = x; y < nb; ++y) {
            int st = y * B + 1, en = min((y + 1) * B, n);
            for (int i = st; i <= en; ++i) {
                int v = a[i];
                cnt[v]++;
                if (cnt[v] % 2 == 0) ev++;
                else if (cnt[v] > 1) ev--;
            }
            pre[x][y] = ev;
        }
    }

    vector<int> tmp(c + 1, 0);
    vector<int> touched;

    auto midCount = [&](int v, int L, int R) -> int {
        if (L > R) return 0;
        auto &pv = pos[v];
        auto l = lower_bound(pv.begin(), pv.end(), L);
        auto r = upper_bound(pv.begin(), pv.end(), R);
        return (int)(r - l);
    };

    long long last = 0;
    while (m--) {
        long long x, y;
        scanf("%lld %lld", &x, &y);
        int L = (int)((x + last) % n) + 1;
        int R = (int)((y + last) % n) + 1;
        if (L > R) swap(L, R);

        int bl = (L - 1) / B, br = (R - 1) / B;
        long long ans = 0;

        if (bl == br) {
            for (int i = L; i <= R; ++i) {
                int v = a[i];
                tmp[v]++;
                if (tmp[v] % 2 == 0) ans++;
                else if (tmp[v] > 1) ans--;
            }
            for (int i = L; i <= R; ++i) tmp[a[i]] = 0;
        } else {
            ans = pre[bl + 1][br - 1];
            int mL = (bl + 1) * B + 1, mR = br * B;
            touched.clear();
            for (int i = L; i <= bl * B + B; ++i) {
                int v = a[i];
                if (tmp[v] == 0) touched.push_back(v);
                tmp[v]++;
                int total = tmp[v] + midCount(v, mL, mR);
                if (total % 2 == 0) ans++;
                else if (total > 1) ans--;
            }
            for (int i = br * B + 1; i <= R; ++i) {
                int v = a[i];
                if (tmp[v] == 0) touched.push_back(v);
                tmp[v]++;
                int total = tmp[v] + midCount(v, mL, mR);
                if (total % 2 == 0) ans++;
                else if (total > 1) ans--;
            }
            for (int v : touched) tmp[v] = 0;
        }

        printf("%lld\n", ans);
        last = ans;
    }
    return 0;
}
// Time: O(n*B + m*B*log n), Memory: O(n + c + (n/B)^2)
