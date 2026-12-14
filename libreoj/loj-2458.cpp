#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// POI2010 Ones. sks(n) = ls + ps - L, with
//   ps = floor(n/2) + (#1-runs)
//   L  = bitlength(n)
//   if second-highest bit is 0: ls = 2^(L-2) + (n without top bit) + 1
//   else                        ls = 2^(L-1)
// Big integers are stored as signed run lengths in a vector<int>
// (positive = run of 1s, negative = run of 0s, LSB first).
static const int MAXLEN = 1000000000;
typedef vector<int> Big;

static inline void appendRun(Big &b, ll len, int val) {
    if (len <= 0) return;
    int ilen = (int)len;
    int v = val ? ilen : -ilen;
    if (!b.empty() && ((b.back() > 0) == (v > 0))) b.back() += v;
    else b.push_back(v);
}
static inline void fixLead(Big &b) {
    while (!b.empty() && b.back() < 0) b.pop_back();
}
struct Iter {
    const Big *b;
    size_t idx;
    ll rem;
    int v;
    Iter(const Big &x) : b(&x), idx(0), rem(0), v(0) {}
    inline void load() {
        while (rem == 0 && idx < b->size()) {
            int x = (*b)[idx++];
            v = x > 0 ? 1 : 0;
            rem = x > 0 ? (ll)x : -(ll)x;
        }
    }
    inline bool next(ll &len, int &val) {
        load();
        if (rem == 0) return false;
        len = rem; val = v; return true;
    }
    inline void consume(ll t) { rem -= t; }
};
static Big addRun(const Big &A, const Big &B) {
    Big res;
    res.reserve(A.size() + B.size() + 8);
    Iter ia(A), ib(B);
    int r = 0;
    while (true) {
        ll la = 0, lb = 0, len;
        int va = 0, vb = 0;
        bool ha = ia.next(la, va);
        bool hb = ib.next(lb, vb);
        if (!ha && !hb) break;
        int v1, v2;
        if (!ha) { len = lb; v1 = 0; v2 = vb; ib.consume(len); }
        else if (!hb) { len = la; v1 = va; v2 = 0; ia.consume(len); }
        else {
            len = la < lb ? la : lb;
            v1 = va; v2 = vb;
            ia.consume(len); ib.consume(len);
        }
        int s = v1 + v2;
        if (s == 0) {
            if (r == 0) appendRun(res, len, 0);
            else { appendRun(res, 1, 1); appendRun(res, len - 1, 0); r = 0; }
        } else if (s == 1) {
            appendRun(res, len, 1 - r);
        } else {
            if (r == 0) { appendRun(res, 1, 0); appendRun(res, len - 1, 1); }
            else appendRun(res, len, 1);
            r = 1;
        }
    }
    if (r == 1) appendRun(res, 1, 1);
    fixLead(res);
    return res;
}
static Big subRun(const Big &A, const Big &B) {
    Big res;
    res.reserve(A.size() + B.size() + 8);
    Iter ia(A), ib(B);
    int r = 0;
    while (true) {
        ll la = 0, lb = 0, len;
        int va = 0, vb = 0;
        bool ha = ia.next(la, va);
        bool hb = ib.next(lb, vb);
        if (!ha && !hb) break;
        int v1, v2;
        if (!ha) { len = lb; v1 = 0; v2 = vb; ib.consume(len); }
        else if (!hb) { len = la; v1 = va; v2 = 0; ia.consume(len); }
        else {
            len = la < lb ? la : lb;
            v1 = va; v2 = vb;
            ia.consume(len); ib.consume(len);
        }
        if (v1 == 0 && v2 == 0) appendRun(res, len, r);
        else if (v1 == 1 && v2 == 0) {
            if (r == 0) appendRun(res, len, 1);
            else { appendRun(res, 1, 0); appendRun(res, len - 1, 1); r = 0; }
        } else if (v1 == 1 && v2 == 1) {
            appendRun(res, len, r);
        } else {
            if (r == 0) { appendRun(res, 1, 1); appendRun(res, len - 1, 0); r = 1; }
            else appendRun(res, len, 0);
        }
    }
    fixLead(res);
    return res;
}
static Big fromInt(ll x) {
    Big b;
    while (x > 0) {
        int bit = (int)(x & 1LL);
        appendRun(b, 1, bit);
        x >>= 1;
    }
    fixLead(b);
    return b;
}
static Big powOfTwo(ll k) {
    Big b;
    if (k > 0) appendRun(b, k, 0);
    appendRun(b, 1, 1);
    return b;
}
int main() {
    int k;
    if (scanf("%d", &k) != 1) return 0;
    vector<int> raw(k);
    ll Lsum = 0;
    for (int i = 0; i < k; ++i) {
        int x;
        if (scanf("%d", &x) != 1) return 0;
        raw[i] = x;
        Lsum += x;
    }
    if (k == 0) return 0;
    if (Lsum == 1) { printf("1\n1\n"); return 0; }
    int topLen = raw[0];
    int second = (topLen >= 2) ? 1 : 0;
    // convert raw to LSB-first signed run vector N
    Big N(k);
    for (int t = 0; t < k; ++t) {
        int orig = k - 1 - t;
        int len = raw[orig];
        int positive = ((orig & 1) == 0);
        N[t] = positive ? len : -len;
    }
    vector<int>().swap(raw);
    ll cnt1 = (k + 1LL) / 2;
    // half = floor(N/2)
    Big half;
    half.reserve(k);
    {
        int first = N[0];
        int alen = first > 0 ? first : -first;
        if (alen > 1) {
            appendRun(half, alen - 1, first > 0 ? 1 : 0);
            for (int i = 1; i < k; ++i) appendRun(half, N[i] > 0 ? N[i] : -(ll)N[i], N[i] > 0 ? 1 : 0);
        } else {
            for (int i = 1; i < k; ++i) appendRun(half, N[i] > 0 ? N[i] : -(ll)N[i], N[i] > 0 ? 1 : 0);
        }
    }
    Big tiny = fromInt(cnt1);
    Big ps = addRun(half, tiny);
    { Big().swap(half); Big().swap(tiny); }
    Big cs = fromInt(Lsum);
    Big ls;
    if (second == 1) {
        ls = powOfTwo(Lsum - 1);
        { Big().swap(N); }
    } else {
        // clear top bit (top run has length 1 when second bit is 0)
        N.pop_back();
        fixLead(N);
        Big pw = powOfTwo(Lsum - 2);
        Big t = addRun(pw, N);
        { Big().swap(pw); Big().swap(N); }
        Big one = fromInt(1);
        ls = addRun(t, one);
        { Big().swap(t); Big().swap(one); }
    }
    Big total = addRun(ls, ps);
    { Big().swap(ls); Big().swap(ps); }
    Big ans = subRun(total, cs);
    { Big().swap(total); Big().swap(cs); }
    int m = (int)ans.size();
    string out;
    out.reserve((size_t)m * 8 + 16);
    char buf[24];
    int len = snprintf(buf, sizeof(buf), "%d\n", m);
    out.append(buf, len);
    for (int i = m - 1; i >= 0; --i) {
        int x = ans[i] > 0 ? ans[i] : -ans[i];
        len = snprintf(buf, sizeof(buf), "%d%c", x, i == 0 ? '\n' : ' ');
        out.append(buf, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
