#include <cstdio>

typedef long long ll;

/* absurdity of a price p: strip trailing zeros, then 2a-1 if last digit is 5, else 2a */
static int absurd(ll p){
    while (p % 10 == 0) p /= 10;
    int a = 0;
    for (ll q = p; q > 0; q /= 10) a++;
    return (p % 10 == 5) ? (2 * a - 1) : (2 * a);
}

int main(){
    int T;
    if (scanf("%d", &T) != 1) return 0;
    ll pw[11];
    pw[0] = 1;
    for (int i = 1; i <= 10; i++) pw[i] = pw[i - 1] * 10;
    while (T--) {
        ll L, R;
        scanf("%lld %lld", &L, &R);
        ll bestP = -1;
        int bestA = 1 << 30;
        for (int t = 0; t <= 9; t++) {
            ll base = pw[t];
            ll lo = (L + base - 1) / base;   /* ceil(L / base) */
            ll hi = R / base;
            if (lo > hi) continue;
            for (int a = 1; a <= 10; a++) {
                ll xlo = lo > pw[a - 1] ? lo : pw[a - 1];
                ll xhi = hi < pw[a] - 1 ? hi : pw[a] - 1;
                if (xlo > xhi) continue;
                /* p = x * base, x has a digits: smallest x whose last digit is 1,2,3,4,6,7,8,9 */
                ll x = xlo;
                if (x % 10 == 0 || x % 10 == 5) x++;
                if (x <= xhi) {
                    ll p = x * base;
                    int aa = absurd(p);
                    if (aa < bestA || (aa == bestA && p < bestP)) { bestA = aa; bestP = p; }
                }
                /* smallest x whose last digit is 5 */
                ll x5 = xlo + ((5 - xlo % 10) + 10) % 10;
                if (x5 <= xhi) {
                    ll p = x5 * base;
                    int aa = absurd(p);
                    if (aa < bestA || (aa == bestA && p < bestP)) { bestA = aa; bestP = p; }
                }
            }
        }
        printf("%lld\n", bestP);
    }
    return 0;
}
