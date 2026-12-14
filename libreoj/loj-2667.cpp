#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007;

string sub1(string s) {
    int i = (int)s.size() - 1;
    while (s[i] == '0') { s[i] = '9'; i--; }
    s[i]--;
    int z = 0;
    while (z + 1 < (int)s.size() && s[z] == '0') z++;
    return s.substr(z);
}
ll decmod(const string& s, ll m) {
    ll r = 0;
    for (char c : s) r = (r * 10 + (c - '0')) % m;
    return r;
}
ll powmod(ll a, ll e, ll mod) {
    ll r = 1; a %= mod;
    while (e) { if (e & 1) r = r * a % mod; a = a * a % mod; e >>= 1; }
    return r;
}
ll scalpowdec(ll base, const string& e, ll mod) {
    ll r = 1; base %= mod;
    for (char ch : e) {
        int d = ch - '0';
        ll r10 = 1;
        for (int t = 0; t < 10; t++) r10 = r10 * r % mod;
        ll bd = 1;
        for (int t = 0; t < d; t++) bd = bd * base % mod;
        r = r10 * bd % mod;
    }
    return r;
}
struct Mat { ll a, b, c, d; };
Mat mul(const Mat& X, const Mat& Y, ll mod) {
    Mat Z;
    Z.a = (X.a * Y.a + X.b * Y.c) % mod;
    Z.b = (X.a * Y.b + X.b * Y.d) % mod;
    Z.c = (X.c * Y.a + X.d * Y.c) % mod;
    Z.d = (X.c * Y.b + X.d * Y.d) % mod;
    return Z;
}
Mat matpowdec(Mat M, const string& e, ll mod) {
    Mat R = {1, 0, 0, 1};
    for (char ch : e) {
        int d = ch - '0';
        Mat R10 = R;
        for (int t = 1; t < 10; t++) R10 = mul(R10, R, mod);
        Mat Md = {1, 0, 0, 1};
        for (int t = 0; t < d; t++) Md = mul(Md, M, mod);
        R = mul(R10, Md, mod);
    }
    return R;
}

int main() {
    ios::sync_with_stdio(false);
    string n, m;
    ll a, b, c, d;
    cin >> n >> m >> a >> b >> c >> d;
    string m1 = sub1(m);
    string n1 = sub1(n);
    ll P, Q;
    if (a == 1) {
        P = 1;
        Q = b * decmod(m1, MOD) % MOD;
    } else {
        ll am = scalpowdec(a, m1, MOD);
        P = am;
        ll inv = powmod(a - 1, MOD - 2, MOD);
        Q = b * ((am - 1 + MOD) % MOD) % MOD * inv % MOD;
    }
    ll cP = c * P % MOD;
    ll rhs = (c * Q % MOD + d) % MOD;
    Mat M = {cP, rhs, 0, 1};
    Mat R = matpowdec(M, n1, MOD);
    ll Fn1 = (R.a + R.b) % MOD;
    ll ans = (P * Fn1 % MOD + Q) % MOD;
    cout << ans << "\n";
    return 0;
}
// Time: O(|n| + |m|), Memory: O(|n| + |m|)
