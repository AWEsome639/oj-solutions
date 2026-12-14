#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1000000000;

int n;
vector<ll> a;

vector<ll> rmin, rmax;
vector<ll> pcnt, pJ, pmin, pminj, pmax, pmaxj, pboth, pbothj;

ll range(int L, int R, const vector<ll> &p) {
    if (L > R) return 0;
    return (p[R] - p[L - 1] + MOD) % MOD;
}

ll solve(int l, int r) {
    if (l == r) return a[l] * a[l] % MOD;
    int mid = (l + r) / 2;
    ll ans = (solve(l, mid) + solve(mid + 1, r)) % MOD;

    int len = r - mid;
    rmin.assign(len + 1, 0);
    rmax.assign(len + 1, 0);
    pcnt.assign(len + 1, 0);
    pJ.assign(len + 1, 0);
    pmin.assign(len + 1, 0);
    pminj.assign(len + 1, 0);
    pmax.assign(len + 1, 0);
    pmaxj.assign(len + 1, 0);
    pboth.assign(len + 1, 0);
    pbothj.assign(len + 1, 0);

    ll mn = a[mid + 1], mx = a[mid + 1];
    for (int t = 1; t <= len; t++) {
        int j = mid + t;
        mn = min(mn, a[j]);
        mx = max(mx, a[j]);
        rmin[t] = mn;
        rmax[t] = mx;
        pcnt[t] = pcnt[t - 1] + 1;
        pJ[t] = (pJ[t - 1] + j) % MOD;
        ll m1 = mn % MOD, x1 = mx % MOD;
        pmin[t] = (pmin[t - 1] + m1) % MOD;
        pminj[t] = (pminj[t - 1] + m1 * j) % MOD;
        pmax[t] = (pmax[t - 1] + x1) % MOD;
        pmaxj[t] = (pmaxj[t - 1] + x1 * j) % MOD;
        ll both = m1 * x1 % MOD;
        pboth[t] = (pboth[t - 1] + both) % MOD;
        pbothj[t] = (pbothj[t - 1] + both * j) % MOD;
    }

    ll minL = a[mid], maxL = a[mid];
    int p1 = 0, p2 = 0;
    for (int i = mid; i >= l; i--) {
        minL = min(minL, a[i]);
        maxL = max(maxL, a[i]);
        while (p1 < len && rmin[p1 + 1] >= minL) p1++;
        while (p2 < len && rmax[p2 + 1] <= maxL) p2++;

        int A1 = 1, A2 = min(p1, p2);
        int B1 = p1 + 1, B2 = p2;
        int C1 = p2 + 1, C2 = p1;
        int D1 = max(p1, p2) + 1, D2 = len;

        ll cntA = range(A1, A2, pcnt);
        ll sumJ = range(A1, A2, pJ);
        ll contrib = minL % MOD * (maxL % MOD) % MOD;
        ll lenSum = (sumJ + cntA - (ll)i * cntA % MOD + MOD) % MOD;
        ans = (ans + contrib * lenSum) % MOD;

        ll sMin = range(B1, B2, pmin);
        ll sMinJ = range(B1, B2, pminj);
        ans = (ans + (maxL % MOD) * ((sMinJ - (ll)(i - 1) * sMin % MOD + MOD) % MOD)) % MOD;

        ll sMax = range(C1, C2, pmax);
        ll sMaxJ = range(C1, C2, pmaxj);
        ans = (ans + (minL % MOD) * ((sMaxJ - (ll)(i - 1) * sMax % MOD + MOD) % MOD)) % MOD;

        ll sBoth = range(D1, D2, pboth);
        ll sBothJ = range(D1, D2, pbothj);
        ans = (ans + (sBothJ - (ll)(i - 1) * sBoth % MOD + MOD) % MOD) % MOD;
    }
    return ans;
}

int main() {
    scanf("%d", &n);
    a.resize(n + 1);
    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);
    printf("%lld\n", solve(1, n));
    return 0;
}
// Time: O(N log N), Memory: O(N)
