#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int B = 250;
int n, m;
vector<ll> a;
int nb;
vector<ll> lazy;
vector<ll> sumv;
vector<ll> blx, brx, bmx;
void rebuild(int b) {
    int L = b * B, R = min(n, (b + 1) * B);
    ll s = 0;
    ll cur = 0, lx = 0;
    for (int i = L; i < R; ++i) { s += a[i]; cur += a[i]; if (cur > lx) lx = cur; }
    sumv[b] = s;
    ll rc = 0, rx = 0;
    for (int i = R - 1; i >= L; --i) { rc += a[i]; if (rc > rx) rx = rc; }
    ll run = 0, mx = 0;
    for (int i = L; i < R; ++i) { run = max(0LL, run + a[i]); if (run > mx) mx = run; }
    blx[b] = lx; brx[b] = rx; bmx[b] = mx;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    a.resize(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    nb = (n + B - 1) / B;
    lazy.assign(nb, 0);
    sumv.assign(nb, 0); blx.assign(nb, 0); brx.assign(nb, 0); bmx.assign(nb, 0);
    for (int b = 0; b < nb; ++b) rebuild(b);
    while (m--) {
        char op; int l, r; cin >> op >> l >> r;
        if (op == 'A') {
            ll x; cin >> x;
            --l; --r;
            int bl = l / B, br = r / B;
            if (bl == br) {
                for (int i = l; i <= r; ++i) a[i] += x;
                rebuild(bl);
            } else {
                for (int i = l, e = (bl + 1) * B - 1; i <= e; ++i) a[i] += x;
                rebuild(bl);
                for (int i = br * B; i <= r; ++i) a[i] += x;
                rebuild(br);
                for (int b = bl + 1; b < br; ++b) lazy[b] += x;
            }
        } else {
            --l; --r;
            int bl = l / B, br = r / B;
            ll ans = 0;
            if (bl == br) {
                ll run = 0;
                for (int i = l; i <= r; ++i) {
                    ll v = a[i] + lazy[bl];
                    run = max(0LL, run + v);
                    if (run > ans) ans = run;
                }
            } else {
                ll accSum = 0, accRx = 0, accMx = 0;
                auto mergeBlock = [&](ll bsum, ll blx, ll brx, ll bmx) {
                    ll nmx = max(accMx, bmx);
                    nmx = max(nmx, accRx + blx);
                    ll nrx = max(brx, bsum + accRx);
                    accSum += bsum;
                    accRx = nrx;
                    accMx = nmx;
                };
                {
                    int i = l, e = min(n, (bl + 1) * B) - 1;
                    ll run = 0; ll mx = 0; ll pref = 0, lx = 0;
                    ll suff = 0, rx = 0; ll s = 0;
                    for (; i <= e; ++i) {
                        ll v = a[i] + lazy[bl];
                        s += v;
                        run = max(0LL, run + v); if (run > mx) mx = run;
                        pref += v; if (pref > lx) lx = pref;
                    }
                    for (int j = e; j >= l; --j) { suff += a[j] + lazy[bl]; if (suff > rx) rx = suff; }
                    mergeBlock(s, lx, rx, mx);
                }
                for (int b = bl + 1; b < br; ++b) {
                    ll ls = lazy[b];
                    int L = b * B, R = min(n, (b + 1) * B);
                    ll realSum = sumv[b] + ls * (R - L);
                    ll run = 0, mx = 0, pref = 0, lx = 0, suff = 0, rx = 0;
                    for (int i = L; i < R; ++i) {
                        ll v = a[i] + ls;
                        run = max(0LL, run + v); if (run > mx) mx = run;
                        pref += v; if (pref > lx) lx = pref;
                    }
                    for (int i = R - 1; i >= L; --i) { suff += a[i] + ls; if (suff > rx) rx = suff; }
                    mergeBlock(realSum, lx, rx, mx);
                }
                {
                    int i = br * B, e = r;
                    ll run = 0, mx = 0, pref = 0, lx = 0, suff = 0, rx = 0, s = 0;
                    for (; i <= e; ++i) {
                        ll v = a[i] + lazy[br];
                        s += v;
                        run = max(0LL, run + v); if (run > mx) mx = run;
                        pref += v; if (pref > lx) lx = pref;
                    }
                    for (int j = e; j >= br * B; --j) { suff += a[j] + lazy[br]; if (suff > rx) rx = suff; }
                    mergeBlock(s, lx, rx, mx);
                }
                ans = accMx;
            }
            cout << ans << "\n";
        }
    }
    return 0;
}
