#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ABC387 C: Snake number = integer >= 10 whose leading digit is strictly larger
// than every other digit. Count such numbers in [L,R] via countSnake(R)-countSnake(L-1).
// For a fixed leading digit t (1..9), every remaining digit has t choices 0..t-1.
// 1) All lengths len=2..n-1: for each t add t^(len-1).
// 2) Length n: for leading digit t < first digit of X: add t^(n-1).
//    For t == first digit: scan suffix left to right; at position i, digits y<t
//    with y < X[i] give min(X[i], t) choices times t^(remaining); continue equal
//    only if X[i] < t; if the whole suffix obeys, count X itself.
static ll ipow(ll b, int e) {
    ll r = 1;
    for (int i = 0; i < e; ++i) r *= b;
    return r;
}

static ll countSnake(ll X) {
    if (X < 10) return 0;
    string s = to_string(X);
    int n = (int)s.size();
    ll ans = 0;
    for (int len = 2; len < n; ++len)
        for (int t = 1; t <= 9; ++t) ans += ipow(t, len - 1);
    int d0 = s[0] - '0';
    for (int t = 1; t <= d0; ++t) {
        if (t < d0) {
            ans += ipow(t, n - 1);
        } else {
            bool ok = true;
            for (int i = 1; i < n; ++i) {
                int xi = s[i] - '0';
                int choices = min(xi, t); // y in [0,t-1] with y < xi
                ans += (ll)choices * ipow(t, n - 1 - i);
                if (xi >= t) { ok = false; break; }
            }
            if (ok) ans += 1;
        }
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll L, R;
    if (!(cin >> L >> R)) return 0;
    cout << countSnake(R) - countSnake(L - 1) << '\n';
    return 0;
}
