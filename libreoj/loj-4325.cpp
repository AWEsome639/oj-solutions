#include <bits/stdc++.h>
using namespace std;

int n;
long long m;
vector<long long> a, t, M;

long long pow2cap(long long e, long long cap) {
    if (e >= 60) return cap + 1;
    long long r = 1;
    for (long long k = 0; k < e; k++) {
        r *= 2;
        if (r > cap) return cap + 1;
    }
    return r;
}

long long eval(long long tau) {
    long long cnt = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] > tau) continue;
        if (M[i] > tau) {
            cnt++;
        } else {
            cnt += pow2cap(tau - M[i] + 1, m);
        }
        if (cnt > m) return m + 1;
    }
    return cnt;
}

int main() {
    scanf("%d %lld", &n, &m);
    a.resize(n); t.resize(n); M.resize(n);
    for (int i = 0; i < n; i++) scanf("%lld", &a[i]);
    for (int i = 0; i < n; i++) {
        scanf("%lld", &t[i]);
        M[i] = a[i] + t[i];
    }
    long long lo = 1, hi = 2000000000LL + 40, ans = -1;
    while (lo <= hi) {
        long long mid = (lo + hi) / 2;
        if (eval(mid) >= m) { ans = mid; hi = mid - 1; }
        else lo = mid + 1;
    }
    if (ans != -1 && eval(ans) == m) printf("%lld\n", ans);
    else printf("-1\n");
    return 0;
}
// Time: O(n log(maxA+maxT)), Memory: O(n)
