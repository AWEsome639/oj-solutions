#include <bits/stdc++.h>
using namespace std;
static const int MOD = 998244353, G = 3;
static int modpow(long long a, long long e) {
    long long r = 1;
    while (e > 0) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return (int)r;
}
static void ntt(vector<int>& a, bool inv) {
    int n = (int)a.size();
    static vector<int> rev;
    static vector<int> roots{0, 1};
    if ((int)rev.size() != n) {
        int lg = 0;
        while ((1 << lg) < n) lg++;
        rev.assign(n, 0);
        for (int i = 0; i < n; i++) {
            int r = 0, x = i;
            for (int b = 0; b < lg; b++) { r = (r << 1) | (x & 1); x >>= 1; }
            rev[i] = r;
        }
    }
    if ((int)roots.size() < n) {
        int k = 0;
        while ((1 << k) < (int)roots.size()) k++;
        roots.resize(n);
        while ((1 << k) < n) {
            int e = modpow(G, (MOD - 1) >> (k + 1));
            for (int i = 1 << (k - 1); i < (1 << k); i++) {
                roots[2 * i] = roots[i];
                roots[2 * i + 1] = (long long)roots[i] * e % MOD;
            }
            k++;
        }
    }
    for (int i = 0; i < n; i++) if (i < rev[i]) swap(a[i], a[rev[i]]);
    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; i += 2 * len) {
            for (int j = 0; j < len; j++) {
                int u = a[i + j];
                int v = (long long)a[i + j + len] * roots[len + j] % MOD;
                int x = u + v; if (x >= MOD) x -= MOD;
                int y = u - v; if (y < 0) y += MOD;
                a[i + j] = x; a[i + j + len] = y;
            }
        }
    }
    if (inv) {
        reverse(a.begin() + 1, a.end());
        int invn = modpow(n, MOD - 2);
        for (int i = 0; i < n; i++) a[i] = (long long)a[i] * invn % MOD;
    }
}
static string trimz(string s) {
    int i = 0;
    while (i + 1 < (int)s.size() && s[i] == '0') i++;
    return s.substr(i);
}
static string multiply(const string& a, const string& b) {
    int n1 = (int)a.size(), n2 = (int)b.size();
    if (a == "0" || b == "0") return "0";
    int need = n1 + n2 - 1;
    int n = 1; while (n < need) n <<= 1;
    vector<int> fa(n, 0), fb(n, 0);
    for (int i = 0; i < n1; i++) fa[i] = a[n1 - 1 - i] - '0';
    for (int i = 0; i < n2; i++) fb[i] = b[n2 - 1 - i] - '0';
    ntt(fa, false); ntt(fb, false);
    for (int i = 0; i < n; i++) fa[i] = (long long)fa[i] * fb[i] % MOD;
    ntt(fa, true);
    vector<int> res; res.reserve(need + 20);
    long long carry = 0;
    for (int i = 0; i < need; i++) {
        long long cur = fa[i] + carry;
        res.push_back((int)(cur % 10));
        carry = cur / 10;
    }
    while (carry > 0) { res.push_back((int)(carry % 10)); carry /= 10; }
    while (res.size() > 1 && res.back() == 0) res.pop_back();
    string out; out.reserve(res.size());
    for (int i = (int)res.size() - 1; i >= 0; i--) out.push_back((char)('0' + res[i]));
    return out;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    string out;
    for (int i = 0; i < n; i++) {
        string a, b; cin >> a >> b;
        a = trimz(a); b = trimz(b);
        out += multiply(a, b);
        out.push_back('\n');
    }
    cout << out;
    return 0;
}
