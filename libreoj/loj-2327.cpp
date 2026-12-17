#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const int MOD = 998244353;

vector<int> facv, ifacv;

ll modpow(ll b, ll e) {
    ll r = 1;
    b %= MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

inline ll C(int n, int k) {
    if (k < 0 || k > n) return 0;
    return (ll)facv[n] * ifacv[k] % MOD * ifacv[n - k] % MOD;
}

// sum_{j=0}^{len-1} C(n,j), 0 <= len <= n+1
ll sumC(int n, int len) {
    if (len <= 0) return 0;
    if (len > n + 1) len = n + 1;
    ll s = 0;
    ll fn = facv[n];
    for (int j = 0; j < len; ++j) {
        ll term = fn * ifacv[j] % MOD * ifacv[n - j] % MOD;
        s += term;
        if (s >= MOD) s -= MOD;
    }
    return s;
}

// Numeric part: values +1 (a), +1/2 (b), -1/2 (c), -1 (d)
// outputs counts of subsets with Y<0, Y=0, Y>0 where Y = 2*sum(values)
// scaled: Y = 2*(#sel +1 - #sel -1) + (#sel +1/2 - #sel -1/2)
void realPart(ll a, ll b, ll c, ll d, ll &tm1, ll &t0, ll &tp1) {
    int P = (int)(a + d);
    int Q = (int)(b + c);
    ll W = 2 * d + c;
    ll totalN = modpow(2, (ll)P + Q);
    if (P == 0) {
        t0 = C(Q, (int)c);
        int len = (int)(Q - c);
        ll p1;
        if (len <= (int)c + 1) p1 = sumC(Q, len);
        else p1 = (totalN - sumC(Q, (int)c + 1) + MOD) % MOD;
        tp1 = p1;
        tm1 = (totalN - t0 - tp1) % MOD;
        if (tm1 < 0) tm1 += MOD;
        return;
    }
    if (Q == 0) {
        t0 = C(P, (int)d);
        int len = (int)(P - d);
        ll p1;
        if (len <= (int)d + 1) p1 = sumC(P, len);
        else p1 = (totalN - sumC(P, (int)d + 1) + MOD) % MOD;
        tp1 = p1;
        tm1 = (totalN - t0 - tp1) % MOD;
        if (tm1 < 0) tm1 += MOD;
        return;
    }
    // band u in [L,R] where k = W - 2u lies in [0,Q]
    ll L = (W >= Q) ? ((W - Q + 1) / 2) : 0;
    ll R = W / 2;
    if (R > P) R = P;
    ll out = 0;
    if (R < P) {
        int len = (int)(P - R);
        if (len <= (int)R + 1) out = sumC(P, len);
        else out = (modpow(2, P) - sumC(P, (int)R + 1) + MOD) % MOD;
    }
    tp1 = out * modpow(2, Q) % MOD;
    t0 = 0;
    if (L > R) {
        tm1 = (totalN - t0 - tp1) % MOD;
        if (tm1 < 0) tm1 += MOD;
        return;
    }
    int kL = (int)(W - 2 * L);
    int kR = (int)(W - 2 * R);
    ll T;
    int u, k;
    if (Q - kR <= kL + 1) {
        // start at R (k = kR), sweep u down to L, k increases by 2
        T = sumC(Q, Q - kR);
        ll qk = C(Q, kR);
        k = kR;
        for (u = (int)R; u >= (int)L; --u) {
            ll cp = C(P, u);
            tp1 = (tp1 + cp * T) % MOD;
            t0 = (t0 + cp * qk) % MOD;
            if (u > (int)L) {
                ll q1 = C(Q, k + 1);
                ll q2 = C(Q, k + 2);
                T = (T - q1 - q2) % MOD;
                if (T < 0) T += MOD;
                qk = q2;
                k += 2;
            }
        }
    } else {
        // start at L (k = kL), sweep u up to R, k decreases by 2
        T = (modpow(2, Q) - sumC(Q, kL + 1) + MOD) % MOD;
        ll qk = C(Q, kL);
        k = kL;
        for (u = (int)L; u <= (int)R; ++u) {
            ll cp = C(P, u);
            tp1 = (tp1 + cp * T) % MOD;
            t0 = (t0 + cp * qk) % MOD;
            if (u < (int)R) {
                ll q1 = C(Q, k - 1);
                ll q2 = C(Q, k - 2);
                T = (T + q1 + qk) % MOD;
                qk = q2;
                k -= 2;
            }
        }
    }
    tm1 = (totalN - t0 - tp1) % MOD;
    if (tm1 < 0) tm1 += MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int Tnum, Cnum;
    if (!(cin >> Tnum >> Cnum)) return 0;
    map<string, int> type;
    // types: 2=+1, 1=+1/2, 0=zero, -1=-1/2, -2=-1, 3=up, -3=down, 4=star
    const char* s0[] = {"LLRR_","LRLR_","LRR_L","LR_LR","RLR_L","RR_LL","R_LLR","R_LRL","_LLRR","_LRLR"};
    const char* s2[] = {"LRRL_","RLRL_","RRL_L"};
    const char* sm2[] = {"R_RLL","_RLLR","_RLRL"};
    const char* s1[] = {"RL_LR"};
    const char* sm1[] = {"LR_RL"};
    const char* sup[] = {"L_LRR"};
    const char* sdn[] = {"LLR_R"};
    const char* sst[] = {"LL_RR","LRL_R","L_RLR"};
    for (int i = 0; i < 10; ++i) type[s0[i]] = 0;
    for (int i = 0; i < 3; ++i) type[s2[i]] = 2;
    for (int i = 0; i < 3; ++i) type[sm2[i]] = -2;
    for (int i = 0; i < 1; ++i) type[s1[i]] = 1;
    for (int i = 0; i < 1; ++i) type[sm1[i]] = -1;
    for (int i = 0; i < 1; ++i) type[sup[i]] = 3;
    for (int i = 0; i < 1; ++i) type[sdn[i]] = -3;
    for (int i = 0; i < 3; ++i) type[sst[i]] = 4;

    struct Item { int tp; ll cnt; };
    struct Query { vector<Item> items; };
    vector<Query> qs(Cnum);
    int maxN = 0;
    for (int qi = 0; qi < Cnum; ++qi) {
        int n; cin >> n;
        ll cnt[8]; // index tp+3 => tp -3..4 -> 0..7
        memset(cnt, 0, sizeof(cnt));
        for (int i = 0; i < n; ++i) {
            string s; ll a; cin >> s >> a;
            int tp = 0;
            map<string,int>::iterator it = type.find(s);
            if (it != type.end()) tp = it->second;
            Item item; item.tp = tp; item.cnt = a; qs[qi].items.push_back(item);
            cnt[tp + 3] += a;
        }
        ll P = cnt[2 + 3] + cnt[-2 + 3];
        ll Q = cnt[1 + 3] + cnt[-1 + 3];
        ll F = cnt[3 + 3] + cnt[-3 + 3];
        ll mx = max(P, max(Q, F));
        if (mx > maxN) maxN = (int)mx;
    }
    facv.resize(maxN + 1);
    ifacv.resize(maxN + 1);
    facv[0] = 1;
    for (int i = 1; i <= maxN; ++i) facv[i] = (ll)facv[i-1] * i % MOD;
    ifacv[maxN] = (int)modpow(facv[maxN], MOD - 2);
    for (int i = maxN; i >= 1; --i) ifacv[i-1] = (ll)ifacv[i] * i % MOD;

    for (int qi = 0; qi < Cnum; ++qi) {
        ll cnt[8];
        memset(cnt, 0, sizeof(cnt));
        for (size_t i = 0; i < qs[qi].items.size(); ++i) {
            int tp = qs[qi].items[i].tp;
            cnt[tp + 3] += qs[qi].items[i].cnt;
        }
        ll a = cnt[2+3], b = cnt[1+3], c = cnt[-1+3], d = cnt[-2+3];
        ll z0 = cnt[0+3], up = cnt[3+3], dn = cnt[-3+3], star = cnt[4+3];
        ll tm1, t0, tp1;
        realPart(a, b, c, d, tm1, t0, tp1);
        int nF = (int)(up + dn);
        int D = (int)dn;
        ll f0 = C(nF, D);
        ll f_1 = C(nF, D - 1);
        ll f1 = C(nF, D + 1);
        ll f_2 = 0, f2 = 0;
        ll totalF = modpow(2, nF);
        if (dn >= 2 && (int)dn <= (int)up) {
            // sum_{i=0}^{D-2} C(nF,i), length D-1
            f_2 = sumC(nF, D - 1);
            ll rest = (f_2 + f_1 + f0 + f1) % MOD;
            f2 = (totalF - rest) % MOD;
            if (f2 < 0) f2 += MOD;
        } else {
            if (up >= 2) f2 = sumC(nF, (int)up - 1); else f2 = 0;
            ll rest = (f2 + f1 + f0 + f_1) % MOD;
            f_2 = (totalF - rest) % MOD;
            if (f_2 < 0) f_2 += MOD;
        }
        ll evenS, oddS;
        if (star > 0) {
            evenS = oddS = modpow(2, star - 1);
        } else {
            evenS = 1; oddS = 0;
        }
        ll totalStarF = modpow(2, star + up + dn);
        ll Lw = tp1 * totalStarF % MOD;
        ll Rw = tm1 * totalStarF % MOD;
        Lw = (Lw + t0 * evenS % MOD * ((f1 + f2) % MOD)) % MOD;
        Rw = (Rw + t0 * evenS % MOD * ((f_1 + f_2) % MOD)) % MOD;
        ll Pw = t0 * evenS % MOD * f0 % MOD;
        ll Nw = t0 * oddS % MOD * ((f1 + f_1 + f0) % MOD) % MOD;
        Lw = (Lw + t0 * oddS % MOD * f2) % MOD;
        Rw = (Rw + t0 * oddS % MOD * f_2) % MOD;
        ll zfac = modpow(2, z0);
        Lw = Lw * zfac % MOD;
        Rw = Rw * zfac % MOD;
        Nw = Nw * zfac % MOD;
        Pw = Pw * zfac % MOD;
        cout << Lw << ' ' << Rw << ' ' << Nw << ' ' << Pw << '\n';
    }
    return 0;
}
