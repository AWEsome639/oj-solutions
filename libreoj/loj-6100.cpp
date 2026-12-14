#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<int> a(n + 1), p(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        scanf("%d", &a[i]);
        p[i] = p[i - 1] ^ a[i];
    }

    vector<int> segL, segR, segOf(n + 1, 0);
    vector<long long> pref;
    pref.push_back(0);

    int i = 1;
    while (i <= n) {
        int l = i;
        while (i + 1 <= n && p[i + 1] >= p[i]) ++i;
        int r = i;
        int id = (int)segL.size();
        segL.push_back(l);
        segR.push_back(r);
        for (int t = l; t <= r; ++t) segOf[t] = id;
        long long len = r - l + 1;
        pref.push_back(pref.back() + len * (len + 1) / 2);
        ++i;
    }

    int m;
    scanf("%d", &m);
    long long last = 0;
    while (m--) {
        long long x, y;
        scanf("%lld %lld", &x, &y);
        int L = (int)((x + last) % n) + 1;
        int R = (int)((y + last) % n) + 1;
        if (L > R) swap(L, R);

        int sL = segOf[L], sR = segOf[R];
        long long ans = 0;
        if (sL == sR) {
            long long len = R - L + 1;
            ans = len * (len + 1) / 2;
        } else {
            long long len1 = segR[sL] - L + 1;
            ans += len1 * (len1 + 1) / 2;
            long long len2 = R - segL[sR] + 1;
            ans += len2 * (len2 + 1) / 2;
            ans += pref[sR] - pref[sL + 1];
        }
        printf("%lld\n", ans);
        last = ans;
    }
    return 0;
}
// Time: O(n + m), Memory: O(n)
