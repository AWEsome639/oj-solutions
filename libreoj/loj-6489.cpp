#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<ll> a(n);
    for (int i = 0; i < n; ++i) scanf("%lld", &a[i]);

    if (m == 0) { puts("0"); return 0; }

    /* merge consecutive equal-sign elements; zeros are transparent */
    vector<ll> blk;
    {
        int sign = 0;
        ll cur = 0;
        for (int i = 0; i < n; ++i) {
            if (a[i] == 0) continue;
            int s = a[i] > 0 ? 1 : -1;
            if (sign == 0) { sign = s; cur = a[i]; }
            else if (s == sign) cur += a[i];
            else { blk.push_back(cur); sign = s; cur = a[i]; }
        }
        if (sign != 0) blk.push_back(cur);
    }

    /* drop negative blocks at both ends, they are never useful */
    int L = 0, R = (int)blk.size() - 1;
    while (L <= R && blk[L] < 0) ++L;
    while (R >= L && blk[R] < 0) --R;

    vector<ll> v;
    v.reserve(max(0, R - L + 1));
    for (int i = L; i <= R; ++i) v.push_back(blk[i]);

    int t = (int)v.size();
    if (t == 0) { puts("0"); return 0; }

    ll ans = 0;
    int cnt = 0;
    for (int i = 0; i < t; ++i)
        if (v[i] > 0) { ans += v[i]; ++cnt; }

    if (cnt <= m) { printf("%lld\n", ans); return 0; }

    vector<int> pre(t), nxt(t);
    vector<char> alive(t, 1);
    for (int i = 0; i < t; ++i) { pre[i] = i - 1; nxt[i] = (i + 1 < t) ? i + 1 : -1; }

    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    for (int i = 0; i < t; ++i) pq.push(make_pair(llabs(v[i]), i));

    int need = cnt - m;
    while (need > 0) {
        pair<ll, int> top = pq.top(); pq.pop();
        int i = top.second;
        if (!alive[i]) continue;
        bool hasL = pre[i] != -1, hasR = nxt[i] != -1;
        if (!hasL || !hasR) {
            /* a boundary block can only be a positive one that we drop */
            if (v[i] < 0) continue;
            ans -= v[i];
            alive[i] = 0;
            if (hasL) nxt[pre[i]] = -1;
            if (hasR) pre[nxt[i]] = -1;
            --need;
        } else {
            /* pay |v[i]|, then merge i with both neighbours */
            ans -= top.first;
            int l = pre[i], r = nxt[i];
            v[i] = v[l] + v[i] + v[r];
            alive[l] = alive[r] = 0;
            pre[i] = pre[l];
            nxt[i] = nxt[r];
            if (pre[i] != -1) nxt[pre[i]] = i;
            if (nxt[i] != -1) pre[nxt[i]] = i;
            pq.push(make_pair(llabs(v[i]), i));
            --need;
        }
    }

    printf("%lld\n", ans);
    return 0;
}
