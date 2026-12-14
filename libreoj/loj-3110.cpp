#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll P = 10000019;

static ll pw(ll a, ll e) {
    ll r = 1; a %= P;
    while (e) {
        if (e & 1) r = r * a % P;
        a = a * a % P;
        e >>= 1;
    }
    return r;
}
static ll norm(ll x) { x %= P; if (x < 0) x += P; return x; }

struct Op {
    int type;
    ll a;   // index for type1/5, value for others
    ll val; // for type1
    ll inv; // inverse of value for type3
    int id;
};

struct FastInput {
    static const int SZ = 1 << 20;
    char buf[SZ]; int pos, len;
    FastInput(): pos(0), len(0) {}
    inline int gc() {
        if (pos >= len) { len = (int)fread(buf, 1, SZ, stdin); pos = 0; if (len <= 0) return -1; }
        return buf[pos++];
    }
    inline ll readLong() {
        int c = gc();
        while (c <= ' ' && c != -1) c = gc();
        int sign = 1;
        if (c == '-') { sign = -1; c = gc(); }
        ll x = 0;
        while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
        return x * sign;
    }
};

int main() {
    FastInput in;
    ll n = in.readLong();
    int q = (int)in.readLong();
    vector<Op> ops(q);
    vector<ll> idxs;
    idxs.reserve(2 * q);
    for (int k = 0; k < q; ++k) {
        int t = (int)in.readLong();
        ops[k].type = t; ops[k].a = 0; ops[k].val = 0; ops[k].inv = 0; ops[k].id = -1;
        if (t == 1) {
            ll i = in.readLong(), v = in.readLong();
            ops[k].a = i;
            ops[k].val = norm(v);
            idxs.push_back(i);
        } else if (t == 5) {
            ll i = in.readLong();
            ops[k].a = i;
            idxs.push_back(i);
        } else if (t == 2 || t == 3 || t == 4) {
            ll v = norm(in.readLong());
            ops[k].a = v;
            if (t == 3 && v != 0) ops[k].inv = pw(v, P - 2);
        }
    }
    sort(idxs.begin(), idxs.end());
    idxs.erase(unique(idxs.begin(), idxs.end()), idxs.end());
    for (int k = 0; k < q; ++k) {
        if (ops[k].type == 1 || ops[k].type == 5) {
            ops[k].id = (int)(lower_bound(idxs.begin(), idxs.end(), ops[k].a) - idxs.begin());
        }
    }
    int t = (int)in.readLong();
    vector<pair<ll, ll>> pairs(t);
    for (int i = 0; i < t; ++i) {
        pairs[i].first = in.readLong();
        pairs[i].second = in.readLong();
    }
    int K = (int)idxs.size();
    vector<ll> base(K, 0);
    vector<int> gen(K, 0);
    int curGen = 1;
    ll nmod = n % P;
    ll M = 1, A = 0, invM = 1, S = 0, ans = 0;
    for (int pi = 0; pi < t; ++pi) {
        int aa = (int)(pairs[pi].first % q);
        int bb = (int)(pairs[pi].second % q);
        int cur = aa;
        for (int j = 1; j <= q; ++j) {
            cur += bb;
            if (cur >= q) cur -= q;
            const Op &o = ops[cur];
            switch (o.type) {
                case 1: {
                    ll oldb = (gen[o.id] == curGen) ? base[o.id] : 0;
                    ll oldv = (A + M * oldb) % P;
                    ll nv = o.val;
                    S += nv - oldv;
                    S %= P;
                    if (S < 0) S += P;
                    ll bv = nv - A;
                    bv %= P; if (bv < 0) bv += P;
                    bv = bv * invM % P;
                    base[o.id] = bv;
                    gen[o.id] = curGen;
                    break;
                }
                case 2: {
                    ll v = o.a;
                    A += v; if (A >= P) A -= P;
                    S = (S + nmod * v) % P;
                    break;
                }
                case 3: {
                    ll v = o.a;
                    if (v == 0) {
                        M = 1; invM = 1; A = 0; S = 0;
                        curGen++;
                    } else {
                        M = M * v % P;
                        A = A * v % P;
                        S = S * v % P;
                        invM = invM * o.inv % P;
                    }
                    break;
                }
                case 4: {
                    M = 1; invM = 1;
                    A = o.a;
                    S = nmod * o.a % P;
                    curGen++;
                    break;
                }
                case 5: {
                    ll bv = (gen[o.id] == curGen) ? base[o.id] : 0;
                    ll v = (A + M * bv) % P;
                    ans += v; if (ans >= P) ans -= P;
                    break;
                }
                case 6: {
                    ans += S; if (ans >= P) ans -= P;
                    break;
                }
            }
        }
    }
    printf("%lld\n", ans);
    return 0;
}
