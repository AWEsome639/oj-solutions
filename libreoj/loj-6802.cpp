#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll gcdll(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }

ll extgcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    ll x1, y1; ll g = extgcd(b, a % b, x1, y1);
    x = y1; y = x1 - (a / b) * y1;
    return g;
}

ll modInv(ll a, ll m) {
    ll x, y; extgcd(a, m, x, y);
    x %= m; if (x < 0) x += m;
    return x;
}

int v2(ll x) { int c = 0; while (x % 2 == 0) { c++; x /= 2; } return c; }
int v5(ll x) { int c = 0; while (x % 5 == 0) { c++; x /= 5; } return c; }

// compare decimal string t + lower(L digits all d) with a
bool leBig(ll t, int L, int d, const string &a) {
    string low;
    if (d == 0) low = string(L, '0');
    else low = string(L, '0' + d);
    string X = to_string(t) + low;
    // strip leading zeros
    size_t p = X.find_first_not_of('0');
    if (p == string::npos) X = "0"; else X = X.substr(p);
    if (X.size() != a.size()) return X.size() < a.size();
    return X <= a;
}

int main() {
    ll b; int d; string a;
    cin >> b >> d >> a;
    int lenA = (int)a.size();
    int c2 = v2(b), c5 = v5(b);
    int ans = 0;
    for (int L = 1; L <= lenA; L++) {
        int h2 = min(c2, L), h5 = min(c5, L);
        ll h = 1;
        for (int i = 0; i < h2; i++) h *= 2;
        for (int i = 0; i < h5; i++) h *= 5;
        bool ok = true;
        if (d != 0) {
            int d2 = v2(d), d5 = v5(d);
            if (d2 < h2 || d5 < h5) ok = false;
        }
        if (!ok) continue;
        ll bp = b / h;
        ll mod = b * h; // = b * h, for dividing later
        ll Dmod = 0, TenMod = 1;
        for (int i = 0; i < L; i++) {
            Dmod = (Dmod * 10 + d) % mod;
            TenMod = (TenMod * 10) % mod;
        }
        ll Dh = Dmod / h;
        ll qh = TenMod / h;
        ll t;
        if (bp == 1) {
            t = 0;
        } else {
            ll invq = modInv(qh % bp, bp);
            t = ((-Dh) % bp + bp) % bp * invq % bp;
        }
        ll upper;
        if (d == 0) {
            upper = b / h;
        } else {
            upper = t;
        }
        if (upper == 0 && d == 0) upper = 1;
        if (leBig(upper, L, d, a)) ans = L;
        else break;
    }
    printf("%d\n", ans);
    return 0;
}
// Time: O(L^2), Memory: O(L)
