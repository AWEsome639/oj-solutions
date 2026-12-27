#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

struct Big {
    int sign; // -1, 0, 1
    ull a[4]; // little-endian magnitude, 256 bits
    Big() : sign(0) { a[0]=a[1]=a[2]=a[3]=0; }
    static Big fromLL(long long x) {
        Big r;
        if (x == 0) return r;
        r.sign = (x > 0) ? 1 : -1;
        ull u = (x > 0) ? (ull)x : (ull)(-x);
        r.a[0] = u; r.a[1]=r.a[2]=r.a[3]=0;
        r.trim();
        return r;
    }
    void trim() {
        if (a[0]==0 && a[1]==0 && a[2]==0 && a[3]==0) sign = 0;
    }
    bool isZero() const { return sign == 0; }
};

static int cmpAbs(const Big& x, const Big& y) {
    for (int i = 3; i >= 0; --i) {
        if (x.a[i] != y.a[i]) return x.a[i] < y.a[i] ? -1 : 1;
    }
    return 0;
}
static int cmpBig(const Big& x, const Big& y) {
    if (x.sign != y.sign) return x.sign < y.sign ? -1 : 1;
    if (x.sign == 0) return 0;
    int c = cmpAbs(x, y);
    return x.sign > 0 ? c : -c;
}
static Big magOf(const Big& x) {
    Big r = x; if (r.sign < 0) r.sign = 1; return r;
}
static Big addAbs(const Big& x, const Big& y) {
    Big r; r.sign = 1;
    ull carry = 0;
    for (int i = 0; i < 4; ++i) {
        unsigned __int128 sum = (unsigned __int128)x.a[i] + y.a[i] + carry;
        r.a[i] = (ull)sum;
        carry = (ull)(sum >> 64);
    }
    r.trim();
    return r;
}
// assumes |x| >= |y|
static Big subAbs(const Big& x, const Big& y) {
    Big r; r.sign = 1;
    ull borrow = 0;
    for (int i = 0; i < 4; ++i) {
        unsigned __int128 a = x.a[i];
        unsigned __int128 b = (unsigned __int128)y.a[i] + borrow;
        if (a >= b) { r.a[i] = (ull)(a - b); borrow = 0; }
        else { r.a[i] = (ull)((a + ((unsigned __int128)1 << 64)) - b); borrow = 1; }
    }
    r.trim();
    return r;
}
static Big addBig(const Big& x, const Big& y) {
    if (x.sign == 0) return y;
    if (y.sign == 0) return x;
    if (x.sign == y.sign) {
        Big r = addAbs(x, y); r.sign = x.sign; r.trim(); return r;
    }
    int c = cmpAbs(x, y);
    if (c == 0) return Big();
    if (c > 0) { Big r = subAbs(x, y); r.sign = x.sign; r.trim(); return r; }
    Big r = subAbs(y, x); r.sign = y.sign; r.trim(); return r;
}
static Big negBig(const Big& x) {
    Big r = x; r.sign = -r.sign; return r;
}
static Big subBig(const Big& x, const Big& y) { return addBig(x, negBig(y)); }

static Big shlBig(const Big& x, int s) {
    Big r;
    if (x.sign == 0 || s == 0) return x;
    r.sign = x.sign;
    int ws = s / 64, bs = s % 64;
    for (int i = 3; i >= 0; --i) {
        int src = i - ws;
        ull v = 0;
        if (src >= 0 && src < 4) v |= (bs ? (x.a[src] << bs) : x.a[src]);
        if (bs && src - 1 >= 0 && src - 1 < 4) v |= (x.a[src-1] >> (64 - bs));
        r.a[i] = v;
    }
    r.trim();
    return r;
}
static Big shrMag(const Big& x, int s) {
    Big r;
    if (x.sign == 0) return r;
    r.sign = 1;
    int ws = s / 64, bs = s % 64;
    for (int i = 0; i < 4; ++i) {
        int src = i + ws;
        ull v = 0;
        if (src < 4) v |= (bs ? (x.a[src] >> bs) : x.a[src]);
        if (bs && src + 1 < 4) v |= (x.a[src+1] << (64 - bs));
        r.a[i] = v;
    }
    r.trim();
    return r;
}
static bool lowNonzero(const Big& x, int s) {
    if (s <= 0 || x.sign == 0) return false;
    int ws = s / 64, bs = s % 64;
    for (int i = 0; i < ws && i < 4; ++i) if (x.a[i] != 0) return true;
    if (bs > 0 && ws < 4) {
        ull mask = (bs == 64) ? ~0ULL : ((1ULL << bs) - 1);
        if ((x.a[ws] & mask) != 0) return true;
    }
    return false;
}
// floor(x / 2^s), result is numeric quotient (still Big)
static Big divPow2Floor(const Big& x, int s) {
    if (x.sign == 0) return Big();
    Big m = magOf(x);
    Big q = shrMag(m, s);
    if (x.sign > 0) {
        if (!q.isZero()) q.sign = 1; else q.sign = 0;
        q.trim();
        return q;
    }
    bool rem = lowNonzero(m, s);
    Big magq = rem ? addBig(q, Big::fromLL(1)) : q;
    if (!magq.isZero()) magq.sign = -1; else magq.sign = 0;
    magq.trim();
    return magq;
}
static bool isIntegerScaled(const Big& x) {
    return !lowNonzero(x, 200);
}
static long long rawToLL(const Big& x) {
    if (x.sign == 0) return 0;
    unsigned long long u = x.a[0];
    return x.sign > 0 ? (long long)u : -(long long)u;
}
static Big scaleInt(long long v) {
    return shlBig(Big::fromLL(v), 200);
}
static Big floorValue(const Big& x) {
    return divPow2Floor(x, 200);
}

// exact value of Hackenbush stalk s, scaled by 2^200
static Big stalkValue(const string& s) {
    Big V = Big(); // 0
    bool hasL = false, hasR = false;
    Big L, R;
    for (char c : s) {
        if (c == 'B') {
            if (!hasL || cmpBig(V, L) > 0) { L = V; hasL = true; }
        } else {
            if (!hasR || cmpBig(V, R) < 0) { R = V; hasR = true; }
        }
        if (!hasL && !hasR) {
            V = Big();
        } else if (!hasL) {
            long long fl = rawToLL(floorValue(R));
            long long v = isIntegerScaled(R) ? (fl - 1) : fl;
            V = scaleInt(v);
        } else if (!hasR) {
            long long fl = rawToLL(floorValue(L));
            V = scaleInt(fl + 1);
        } else {
            Big found;
            bool ok = false;
            for (int s = 200; s >= 0; --s) {
                Big q = divPow2Floor(L, s);
                Big q1 = addBig(q, Big::fromLL(1));
                Big cand = shlBig(q1, s);
                if (cmpBig(cand, R) < 0) { found = cand; ok = true; break; }
            }
            if (ok) V = found;
        }
    }
    return V;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        string s1, s2;
        cin >> s1 >> s2;
        Big total = addBig(stalkValue(s1), stalkValue(s2));
        cout << (total.sign > 0 ? "Win\n" : "Loss\n");
    }
    return 0;
}
