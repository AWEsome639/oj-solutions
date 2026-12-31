#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vector<ll> qn(T);
    vector<ll> ans(T, 0);
    for (int i = 0; i < T; i++) scanf("%lld", &qn[i]);
    vector<int> ord(T);
    for (int i = 0; i < T; i++) ord[i] = i;
    sort(ord.begin(), ord.end(), [&](int a, int b) { return qn[a] < qn[b]; });
    int qi = 0;

    // base primes up to 12000 (enough for sqrt(1.44e8))
    const int BASE = 12000;
    vector<char> isComp(BASE + 1, 0);
    vector<int> baseP;
    for (int i = 2; i <= BASE; i++) {
        if (!isComp[i]) {
            baseP.push_back(i);
            for (ll j = (ll)i * i; j <= BASE; j += i) isComp[(int)j] = 1;
        }
    }

    ll B = 0, O = 0;              // cumulative bits, cumulative ones
    // prime 2 = "10" (the odd-only scan below never sees it)
    {
        int len = 2;
        while (qi < T && qn[ord[qi]] < B + len) {
            ll r = qn[ord[qi]] - B;
            ans[ord[qi]] = O + (r <= 0 ? 0 : __builtin_popcountll((unsigned long long)(2 >> (len - (int)r))));
            qi++;
        }
        B += len; O += 1;
    }
    ll segLo = 1, segHi = 0;
    const ll SEG = 4000000;       // values per segment
    while (qi < T) {
        segLo = segHi + 1;
        if (segLo % 2 == 0) segLo++;              // odd only
        segHi = segLo + SEG;
        ll nOdd = (segHi - segLo) / 2 + 1;
        vector<char> mark(nOdd, 0);
        for (int p : baseP) {
            if (p == 2) continue;
            ll st = max((ll)p * p, ((segLo + p - 1) / p) * (ll)p);
            if (st % 2 == 0) st += p;
            for (ll v = st; v <= segHi; v += 2LL * p) mark[(v - segLo) / 2] = 1;
        }
        for (ll k = 0; k < nOdd; k++) {
            if (mark[k]) continue;
            ll p = segLo + 2 * k;
            if (p < 3) { if (p == 3) {} continue; }   // skip 1
            int len = 64 - __builtin_clzll((unsigned long long)p);
            while (qi < T && qn[ord[qi]] < B + len) {
                ll r = qn[ord[qi]] - B;
                ll v = (r <= 0) ? 0 : __builtin_popcountll((unsigned long long)(p >> (len - (int)r)));
                ans[ord[qi]] = O + v;
                qi++;
            }
            B += len;
            O += __builtin_popcountll((unsigned long long)p);
            if (qi >= T) break;
        }
    }
    for (int i = 0; i < T; i++) printf("%lld\n", ans[i]);
    return 0;
}
