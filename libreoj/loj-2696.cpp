#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int M1 = 1000000007;
static const int M2 = 1000000009;
static const int BASE = 911382323;
static const int BUFSZ = 1 << 25;
static char inbuf[BUFSZ];
int inlen, inpos;
inline int rc() {
    if (inpos >= inlen) { inlen = (int)fread(inbuf, 1, BUFSZ, stdin); inpos = 0; if (!inlen) return -1; }
    return inbuf[inpos++];
}
bool readInt(int &x) {
    int c; while ((c = rc()) != -1 && (c < '0' || c > '9')) {}
    if (c == -1) return false;
    x = 0; while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = rc(); }
    return true;
}
int main() {
    int n;
    if (!readInt(n)) return 0;
    string s;
    s.reserve(n);
    int c;
    while ((c = rc()) != -1 && (c < 'a' || c > 'z')) {}
    s.push_back((char)c);
    for (int i = 1; i < n; i++) s.push_back((char)rc());
    vector<int> pref1(n + 1), pref2(n + 1), pw1(n + 1), pw2(n + 1);
    pw1[0] = pw2[0] = 1;
    for (int i = 0; i < n; i++) {
        pref1[i + 1] = ((ll)pref1[i] * BASE + (s[i] - 'a' + 1)) % M1;
        pref2[i + 1] = ((ll)pref2[i] * BASE + (s[i] - 'a' + 1)) % M2;
        pw1[i + 1] = (ll)pw1[i] * BASE % M1;
        pw2[i + 1] = (ll)pw2[i] * BASE % M2;
    }
    vector<int> spf(n + 1);
    for (int i = 0; i <= n; i++) spf[i] = i;
    for (int i = 2; (ll)i * i <= n; i++)
        if (spf[i] == i)
            for (int j = i * i; j <= n; j += i)
                if (spf[j] == j) spf[j] = i;
    auto equalHash = [&](int l1, int l2, int len) -> bool {
        int r1 = l1 + len, r2 = l2 + len;
        ll h1a = pref1[r1] - (ll)pref1[l1] * pw1[len] % M1; if (h1a < 0) h1a += M1;
        ll x1 = pref1[r2] - (ll)pref1[l2] * pw1[len] % M1; if (x1 < 0) x1 += M1;
        if (h1a != x1) return false;
        ll h2a = pref2[r1] - (ll)pref2[l1] * pw2[len] % M2; if (h2a < 0) h2a += M2;
        ll x2 = pref2[r2] - (ll)pref2[l2] * pw2[len] % M2; if (x2 < 0) x2 += M2;
        return h2a == x2;
    };
    int q; readInt(q);
    string out; out.reserve((size_t)q * 8);
    for (int qi = 0; qi < q; qi++) {
        int a, b; readInt(a); readInt(b);
        int l = a - 1, len = b - a + 1;
        int p = len, x = len;
        while (x > 1) {
            int f = spf[x];
            while (x % f == 0) x /= f;
            while (p % f == 0) {
                int cand = p / f;
                if (equalHash(l, l + cand, len - cand)) p = cand;
                else break;
            }
        }
        out += to_string(p);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
