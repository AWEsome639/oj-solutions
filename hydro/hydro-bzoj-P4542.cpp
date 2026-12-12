#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

namespace io {
static const int SZB = 1 << 22;
static char buf[SZB];
static int len = 0, pos = 0;
inline int gc() {
    if (pos == len) {
        len = (int)fread(buf, 1, SZB, stdin);
        pos = 0;
        if (len <= 0) return -1;
    }
    return (unsigned char)buf[pos++];
}
inline bool rd(ll &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    ll v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    out = v;
    return true;
}
inline bool rds(string &s) {
    int c = gc();
    while (c != -1 && (c == ' ' || c == '\n' || c == '\r' || c == '\t')) c = gc();
    if (c == -1) return false;
    s.clear();
    while (c != -1 && c != ' ' && c != '\n' && c != '\r' && c != '\t') {
        s.push_back((char)c);
        c = gc();
    }
    return true;
}
}  // namespace io

static inline ll modpow(ll a, ll e, ll mod) {
    a %= mod;
    ll r = 1 % mod;
    while (e > 0) {
        if (e & 1) r = r * a % mod;
        a = a * a % mod;
        e >>= 1;
    }
    return r;
}

struct Qry {
    int l, r, id;
};

int main() {
    ll P;
    if (!io::rd(P)) return 0;
    string S;
    if (!io::rds(S)) return 0;
    ll Mll;
    if (!io::rd(Mll)) return 0;
    int M = (int)Mll;
    int n = (int)S.size();

    vector<ll> ans((size_t)max(M, 1), 0);

    if (P == 2 || P == 5) {
        /* divisible iff last digit divisible (P=2 or 5) */
        vector<int> cnt(n + 1, 0);
        vector<ll> spos(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            int ok = (((S[i - 1] - '0') % (int)P) == 0) ? 1 : 0;
            cnt[i] = cnt[i - 1] + ok;
            spos[i] = spos[i - 1] + (ok ? (ll)i : 0LL);
        }
        for (int qi = 0; qi < M; ++qi) {
            ll fr, to;
            if (!io::rd(fr)) { ans[qi] = 0; continue; }
            io::rd(to);
            if (fr > to || fr < 1 || to > n) { ans[qi] = 0; continue; }
            ll c = (ll)cnt[(int)to] - (ll)cnt[(int)fr - 1];
            ll s = spos[(int)to] - spos[(int)fr - 1];
            ans[qi] = s - (fr - 1) * c;
        }
    } else {
        /* g[i]=value(S[1..i])*10^{-i} mod P; S[l..r] divisible iff g[r]==g[l-1] */
        vector<ll> pw(n + 1), invp(n + 1), r(n + 1), g(n + 1);
        pw[0] = 1 % P;
        for (int i = 1; i <= n; ++i) pw[i] = pw[i - 1] * 10 % P;
        r[0] = 0;
        for (int i = 1; i <= n; ++i) r[i] = (r[i - 1] * 10 + (ll)(S[i - 1] - '0')) % P;
        ll inv10 = modpow(10 % P, P - 2, P);
        invp[0] = 1 % P;
        for (int i = 1; i <= n; ++i) invp[i] = invp[i - 1] * inv10 % P;
        for (int i = 0; i <= n; ++i) g[i] = r[i] * invp[i] % P;

        vector<ll> vals(g);
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        int K = (int)vals.size();
        vector<int> id(n + 1);
        for (int i = 0; i <= n; ++i)
            id[i] = (int)(lower_bound(vals.begin(), vals.end(), g[i]) - vals.begin());

        vector<Qry> qs;
        qs.reserve((size_t)M);
        for (int qi = 0; qi < M; ++qi) {
            ll fr, to;
            if (!io::rd(fr)) { ans[qi] = 0; continue; }
            io::rd(to);
            if (fr < 1 || to > n || fr > to) { ans[qi] = 0; continue; }
            qs.push_back(Qry{(int)fr - 1, (int)to, qi});
        }
        int QN = (int)qs.size();
        if (QN > 0) {
            int B = (int)((double)(n + 1) / sqrt((double)QN) + 0.5);
            if (B < 1) B = 1;
            sort(qs.begin(), qs.end(), [B](const Qry &a, const Qry &b) {
                int ba = a.l / B, bb = b.l / B;
                if (ba != bb) return ba < bb;
                if (ba & 1) return a.r > b.r;
                return a.r < b.r;
            });
            vector<int> cnt((size_t)K, 0);
            int cl = 0, cr = -1;
            ll cur = 0;
            for (int k = 0; k < QN; ++k) {
                const Qry &q = qs[(size_t)k];
                while (cr < q.r) { ++cr; cur += (ll)cnt[(size_t)id[cr]]++; }
                while (cl > q.l) { --cl; cur += (ll)cnt[(size_t)id[cl]]++; }
                while (cr > q.r) { cur -= (ll)--cnt[(size_t)id[cr]]; --cr; }
                while (cl < q.l) { cur -= (ll)--cnt[(size_t)id[cl]]; ++cl; }
                ans[(size_t)q.id] = cur;
            }
        }
    }

    {
        string out;
        out.reserve(1 << 21);
        char tmp[32];
        for (int i = 0; i < M; ++i) {
            int ln = snprintf(tmp, sizeof(tmp), "%lld\n", ans[(size_t)i]);
            if (ln > 0) out.append(tmp, (size_t)ln);
            if (out.size() >= (1u << 20)) {
                fwrite(out.data(), 1, out.size(), stdout);
                out.clear();
            }
        }
        if (!out.empty()) fwrite(out.data(), 1, out.size(), stdout);
    }
    return 0;
}
