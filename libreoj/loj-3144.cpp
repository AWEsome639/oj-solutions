#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
typedef unsigned long long ull;
static char buf[1 << 25];
int buflen, bufpos;
inline int readch() {
    if (bufpos >= buflen) { buflen = (int)fread(buf, 1, sizeof(buf), stdin); bufpos = 0; if (!buflen) return -1; }
    return buf[bufpos++];
}
template<class T> inline bool readInt(T &out) {
    int c; while ((c = readch()) != -1 && (c < '0' || c > '9')) {}
    if (c == -1) return false;
    T v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = readch(); }
    out = v; return true;
}
void print128(i128 x) {
    if (x == 0) { puts("0"); return; }
    char s[64]; int p = 0;
    while (x > 0) { s[p++] = char('0' + (int)(x % 10)); x /= 10; }
    while (p) putchar(s[--p]);
    putchar('\n');
}
ll gcdll(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }
int main() {
    ll n, A, B;
    if (!readInt(n)) return 0;
    readInt(A); readInt(B);
    ll d = B + 1;
    ll g = gcdll(A, d);
    ll L = A / g;
    i128 T = (i128)B * (i128)L;
    vector<pair<i128,i128>> segs;
    segs.reserve((size_t)n * 2);
    bool full = false;
    for (ll i = 0; i < n; i++) {
        ll l, r; readInt(l); readInt(r);
        if (full) continue;
        i128 len = (i128)r - l + 1;
        if (len >= T) { full = true; continue; }
        i128 start = (i128)l % T;
        i128 end = start + len;
        if (end <= T) segs.push_back({start, end});
        else { segs.push_back({start, T}); segs.push_back({0, end - T}); }
    }
    if (full) { print128(T); return 0; }
    sort(segs.begin(), segs.end());
    i128 ans = 0, curL = 0, curR = 0;
    bool has = false;
    for (auto &pr : segs) {
        i128 l = pr.first, r = pr.second;
        if (!has) { curL = l; curR = r; has = true; }
        else if (l <= curR) { if (r > curR) curR = r; }
        else { ans += curR - curL; curL = l; curR = r; }
    }
    if (has) ans += curR - curL;
    print128(ans);
    return 0;
}
