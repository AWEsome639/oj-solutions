#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const ll MOD = 1000000007LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    if (!(cin >> s)) return 0;
    ll G = 1; // sum over subsequences T of (number of distinct subsequences of T including empty)
    ll B[26];
    for (int i = 0; i < 26; i++) B[i] = 0;
    for (size_t i = 0; i < s.size(); i++) {
        int c = s[i] - 'a';
        ll oldG = G;
        ll nG = (3 * G - B[c]) % MOD;
        if (nG < 0) nG += MOD;
        for (int x = 0; x < 26; x++) {
            if (x == c) B[x] = (B[x] + oldG) % MOD;
            else B[x] = (2 * B[x]) % MOD;
        }
        G = nG;
    }
    ll two = 1;
    for (size_t i = 0; i < s.size(); i++) two = two * 2 % MOD;
    ll ans = (G - two) % MOD;
    if (ans < 0) ans += MOD;
    printf("%lld\n", ans);
    return 0;
}
