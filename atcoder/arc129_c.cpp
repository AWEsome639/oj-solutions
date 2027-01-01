#include <cstdio>
#include <cmath>
#include <vector>
using namespace std;
typedef long long ll;

static ll tri(ll x) { return x * (x + 1) / 2; }

static bool istri(ll v, ll &k) {
    if (v < 0) return false;
    ll d = 8 * v + 1;
    ll r = (ll)(sqrtl((long double)d) + 0.5);
    for (ll t = r > 1 ? r - 1 : 1; t <= r + 1; t++)
        if (t * t == d) {
            if ((t - 1) % 2 != 0) return false;
            k = (t - 1) / 2;
            return tri(k) == v;
        }
    return false;
}

/* count substrings divisible by 7, using q_i = prefix_i * 3^{-i} (mod 7) */
static ll countDiv(const vector<int> &s) {
    int inv3pow = 1; /* 3^{-i} mod 7 */
    int p = 0;       /* prefix mod 7 */
    ll cnt[7] = {0, 0, 0, 0, 0, 0, 0};
    cnt[0] = 1; /* prefix position 0 */
    for (size_t i = 0; i < s.size(); i++) {
        p = (10 * p + s[i]) % 7;
        inv3pow = inv3pow * 5 % 7; /* 5 = 3^{-1} mod 7 */
        cnt[(int)((ll)p * inv3pow % 7)]++;
    }
    ll tot = 0;
    for (int v = 0; v < 7; v++) tot += cnt[v] * (cnt[v] - 1) / 2;
    return tot;
}

static void emit(const vector<int> &s) {
    for (size_t i = 0; i < s.size(); i++) putchar('0' + s[i]);
    putchar('\n');
}

int main() {
    ll N;
    if (scanf("%lld", &N) != 1) return 0;

    /* try two blocks: 7^a x 7^b, count = T(a) + T(b) */
    for (ll a = 0; tri(a) <= N && a <= 1500; a++) {
        ll rem = N - tri(a), b;
        if (!istri(rem, b)) continue;
        vector<int> s;
        for (ll i = 0; i < a; i++) s.push_back(7);
        if (b > 0) {
            if (a > 0) s.push_back(1);
            for (ll i = 0; i < b; i++) s.push_back(7);
        }
        if (countDiv(s) == N) { emit(s); return 0; }
    }

    /* three blocks: 7^a x1 7^b x2 7^c */
    for (ll a = 0; tri(a) <= N && a <= 1500; a++) {
        for (ll b = 0; tri(a) + tri(b) <= N && b <= 1500; b++) {
            ll rem = N - tri(a) - tri(b), c;
            if (!istri(rem, c)) continue;
            for (int x1 = 1; x1 <= 9; x1++) {
                if (x1 == 7) continue;
                for (int x2 = 1; x2 <= 9; x2++) {
                    if (x2 == 7) continue;
                    vector<int> s;
                    for (ll i = 0; i < a; i++) s.push_back(7);
                    if (a + b + c == 0) continue;
                    s.push_back(x1);
                    for (ll i = 0; i < b; i++) s.push_back(7);
                    s.push_back(x2);
                    for (ll i = 0; i < c; i++) s.push_back(7);
                    if (countDiv(s) == N) { emit(s); return 0; }
                }
            }
        }
    }
    return 0;
}
