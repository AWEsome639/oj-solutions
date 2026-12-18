#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    if (fopen("chord.in", "r")) {
        freopen("chord.in", "r", stdin);
        freopen("chord.out", "w", stdout);
    }
    int c, t;
    if (scanf("%d %d", &c, &t) != 2) return 0;
    while (t--) {
        ll a, b;
        scanf("%lld %lld", &a, &b);
        if (a > b) swap(a, b);
        ll d = b - a;
        if (d == 0) {
            printf("%lld\n", a);
            continue;
        }
        lll best = -1;
        for (ll g = 1; g * g <= d; ++g) {
            if (d % g != 0) continue;
            ll divs[2] = {g, d / g};
            for (int it = 0; it < 2; ++it) {
                ll gg = divs[it];
                if (it == 1 && gg == g) continue;
                ll k = (a + gg - 1) / gg;
                lll val = (lll)gg * k * k + (lll)d * k;
                if (best < 0 || val < best) best = val;
            }
        }
        // print __int128
        if (best == 0) { printf("0\n"); continue; }
        string s;
        while (best > 0) { s.push_back('0' + (int)(best % 10)); best /= 10; }
        reverse(s.begin(), s.end());
        printf("%s\n", s.c_str());
    }
    return 0;
}
