#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

class FastInput {
    static const int SZ = 1 << 20;
    char buf[SZ];
    int pos, len;
public:
    FastInput() : pos(0), len(0) {}
    inline char getChar() {
        if (pos >= len) {
            len = (int)fread(buf, 1, SZ, stdin);
            pos = 0;
            if (len == 0) return 0;
        }
        return buf[pos++];
    }
    inline bool readLong(long long &out) {
        char c = getChar();
        while (c != 0 && c <= ' ') c = getChar();
        if (c == 0) return false;
        bool neg = false;
        if (c == '-') { neg = true; c = getChar(); }
        long long v = 0;
        while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = getChar(); }
        out = neg ? -v : v;
        return true;
    }
};


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    FastInput in;
    ll tc = 0;
    if (!in.readLong(tc)) return 0;
    while (tc--) {
        ll n = 0;
        ll l0 = 0, l1 = 0, s0 = 0, s1 = 0;
        in.readLong(n); in.readLong(l0); in.readLong(l1); in.readLong(s0); in.readLong(s1);
        int m = (int)n - 1;
        vector<ll> p0(m), d0(m), p1(m), d1(m);
        for (int i = 0; i < m; ++i) in.readLong(p0[i]);
        for (int i = 0; i < m; ++i) in.readLong(d0[i]);
        for (int i = 0; i < m; ++i) in.readLong(p1[i]);
        for (int i = 0; i < m; ++i) in.readLong(d1[i]);

        // a: minimum cost with striker 0 holding the ball at the current point
        // b: minimum cost with striker 1 holding the ball at the current point
        ll a = l0, b = l1;
        for (int i = 0; i < m; ++i) {
            ll na = min(a + d0[i], b + p1[i]);  // striker 0 dribbles, or striker 1 passes
            ll nb = min(b + d1[i], a + p0[i]);  // striker 1 dribbles, or striker 0 passes
            a = na;
            b = nb;
        }
        printf("%lld\n", min(a + s0, b + s1));
    }
    return 0;
}
