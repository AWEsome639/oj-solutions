// UOJ #342 【清华集训2017】福若格斯 (Frogs)
// Partizan game (normal play) on 5 cells, L=frogs facing right (small d), R=facing left (small m).
// 23 reachable states from LL_RR.  CGT values (verified by exhaustive play solver):
//   0            : LLRR_ LRLR_ LRR_L LR_LR RLR_L RR_LL R_LLR R_LRL _LLRR _LRLR
//   +1           : LRRL_ RLRL_ RRL_L
//   -1           : R_RLL _RLLR _RLRL
//   +1/2         : RL_LR          -1/2 : LR_RL
//   *            : LRL_R L_RLR LL_RR   (LL_RR = {up|down} = *)
//   up  (+eps)   : L_LRR          down (-eps) : LLR_R
// x = Q + a*up + b*  (b in {0,1});  Q>0 -> L, Q<0 -> R;
// Q=0: a>=2 L; a=1: b even L else N; a=0: b even P else N; a=-1: b even R else N; a<=-2 R.
// Counting: #subsets with given Q (= number part) via Vandermonde-collapsed single sums.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;
typedef long long ll;
static const ll MOD = 998244353;

static vector<ll> fact, invfact, invv, pow2v;

static ll pw2(int e) { return pow2v[e]; }

static void init(int maxm) {
    // ensure tables cover maxm
    if ((int)pow2v.size() > maxm) return;
    int old = (int)pow2v.size();
    int need = maxm + 5;
    fact.resize(need); invfact.resize(need); invv.resize(need); pow2v.resize(need);
    if (old == 0) {
        fact[0] = 1;
        for (int i = 1; i < need; i++) fact[i] = fact[i - 1] * i % MOD;
        invfact[need - 1] = 1;
        // Fermat inverse of fact[need-1]
        ll b = fact[need - 1], e = MOD - 2, r = 1;
        while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
        invfact[need - 1] = r;
        for (int i = need - 1; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;
        invv[1] = 1;
        for (int i = 2; i < need; i++) invv[i] = (MOD - (MOD / i) * invv[MOD % i] % MOD) % MOD;
        pow2v[0] = 1;
        for (int i = 1; i < need; i++) pow2v[i] = pow2v[i - 1] * 2 % MOD;
    } else {
        for (int i = old; i < need; i++) {
            fact[i] = fact[i - 1] * i % MOD;
            pow2v[i] = pow2v[i - 1] * 2 % MOD;
        }
        // recompute inverse factorial tail & inverses for new range
        invfact[need - 1] = 1;
        ll b = fact[need - 1], e = MOD - 2, r = 1;
        while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
        invfact[need - 1] = r;
        for (int i = need - 1; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;
        for (int i = old; i < need; i++) {
            if (i == 1) invv[1] = 1;
            else invv[i] = (MOD - (MOD / i) * invv[MOD % i] % MOD) % MOD;
        }
    }
}

// 23 legal states, mapped to value class
// 0..7 = class id; class: 0 zero,1 +1,2 +1/2,3 -1/2,4 -1,5 *,6 up,7 down
struct HM {
    unordered_map<string, int> mp;
    HM() {
        const char *zero[] = {"LLRR_","LRLR_","LRR_L","LR_LR","RLR_L","RR_LL","R_LLR","R_LRL","_LLRR","_LRLR"};
        const char *one[]  = {"LRRL_","RLRL_","RRL_L"};
        const char *none[] = {"R_RLL","_RLLR","_RLRL"};
        const char *star[] = {"LRL_R","L_RLR","LL_RR"};
        for (int i = 0; i < 10; i++) mp[zero[i]] = 0;
        for (int i = 0; i < 3; i++)  mp[one[i]]  = 1;
        for (int i = 0; i < 3; i++)  mp[none[i]] = 4;
        for (int i = 0; i < 3; i++)  mp[star[i]] = 5;
        mp["LR_RL"] = 3;
        mp["RL_LR"] = 2;
        mp["L_LRR"] = 6;
        mp["LLR_R"] = 7;
    }
};

int main() {
    int T, C;
    if (scanf("%d %d", &T, &C) != 2) return 0;
    HM hm;
    // read everything; need max m for table size
    struct Group { vector<pair<string,int> > items; };
    vector<Group> groups(C);
    int maxm = 0;
    for (int g = 0; g < C; g++) {
        int n;
        if (scanf("%d", &n) != 1) abort();
        if (n < 1 || n > 23) abort();
        long long sum = 0;
        for (int i = 0; i < n; i++) {
            char buf[16];
            int a;
            if (scanf("%15s %d", buf, &a) != 2) abort();
            string s(buf);
            if (s.size() != 5 || !hm.mp.count(s)) abort();  // illegal / unreachable state
            if (a < 1 || a > 1000000) abort();
            groups[g].items.push_back(make_pair(s, a));
            sum += a;
            if (sum > 1000000) abort();
        }
        if ((int)sum > maxm) maxm = (int)sum;
    }
    init(maxm + 2);

    vector<ll> rowBE, sufBE, rowUD;
    for (int g = 0; g < C; g++) {
        long long A = 0, B = 0, D = 0, E = 0, S = 0, U = 0, V = 0, Z = 0;
        for (size_t i = 0; i < groups[g].items.size(); i++) {
            int a = groups[g].items[i].second;
            switch (hm.mp[groups[g].items[i].first]) {
                case 0: Z += a; break;
                case 1: A += a; break;
                case 2: B += a; break;
                case 3: E += a; break;
                case 4: D += a; break;
                case 5: S += a; break;
                case 6: U += a; break;
                case 7: V += a; break;
            }
        }
        // ---------- number part: Q = i + j/2 - k - l/2, i~Bin(A), j~Bin(B), k~Bin(D), l~Bin(E)
        // delta = i-k, eps = j-l ; #pairs = C(A+D, D+delta) * C(B+E, E+eps)
        int nAD = (int)(A + D), nBE = (int)(B + E), nUD = (int)(U + V);
        rowBE.assign(nBE + 1, 0); rowBE[0] = 1;
        for (int k = 1; k <= nBE; k++) rowBE[k] = rowBE[k - 1] * (ll)(nBE - k + 1) % MOD * invv[k] % MOD;
        sufBE.assign(nBE + 2, 0);
        for (int k = nBE; k >= 0; k--) sufBE[k] = (sufBE[k + 1] + rowBE[k]) % MOD;
        ll totalBE = pw2(nBE);
        ll totalNum = pw2((int)(A + B + D + E));
        ll Npos = 0, N0 = 0;
        // iterate delta from -D..A ; row C(nAD, D+delta)
        ll cur = 1;  // C(nAD, 0)
        int idx = 0;
        for (long long delta = -D; delta <= A; delta++, idx++) {
            if (idx > 0) cur = cur * (ll)(nAD - idx + 1) % MOD * invv[idx] % MOD;  // C(nAD, idx)
            // N0: eps = -2*delta  -> index s = E + eps
            long long s0 = E - 2 * delta;
            if (s0 >= 0 && s0 <= nBE) N0 = (N0 + cur * rowBE[(int)s0]) % MOD;
            // Npos: eps >= -2*delta+1 -> index s >= E-2*delta+1
            long long t = E - 2 * delta + 1;
            ll tail;
            if (t <= 0) tail = totalBE;
            else if (t > nBE) tail = 0;
            else tail = sufBE[(int)t];
            Npos = (Npos + cur * tail) % MOD;
        }
        ll Nneg = ((totalNum - Npos - N0) % MOD + MOD) % MOD;
        // ---------- up/down part: a = u-v, #pairs with diff t = C(U+V, V+t)
        rowUD.assign(nUD + 1, 0); rowUD[0] = 1;
        for (int k = 1; k <= nUD; k++) rowUD[k] = rowUD[k - 1] * (ll)(nUD - k + 1) % MOD * invv[k] % MOD;
        ll totalUD = pw2(nUD);
        ll A0 = (V <= nUD) ? rowUD[(int)V] : 0;
        ll A1 = (V + 1 <= nUD) ? rowUD[(int)(V + 1)] : 0;
        ll Am1 = (V >= 1) ? rowUD[(int)(V - 1)] : 0;
        ll A2pos = 0, A2neg = 0;
        for (int k = (int)V + 2; k <= nUD; k++) A2pos += rowUD[k];
        for (int k = 0; k <= (int)V - 2; k++) A2neg += rowUD[k];
        A2pos %= MOD; A2neg %= MOD;
        // ---------- star part: S indistinguishable * games -> parity
        ll totalS = pw2((int)S);
        ll Beven, Bodd;
        if (S >= 1) { Beven = pw2((int)S - 1); Bodd = pw2((int)S - 1); }
        else { Beven = 1; Bodd = 0; }
        ll zf = pw2((int)Z);
        ll L = (Npos % MOD) * totalUD % MOD * totalS % MOD;
        L = (L + N0 * ((A2pos * totalS + A1 * Beven) % MOD)) % MOD;
        ll R = (Nneg % MOD) * totalUD % MOD * totalS % MOD;
        R = (R + N0 * ((A2neg * totalS + Am1 * Beven) % MOD)) % MOD;
        ll Nn = N0 * Bodd % MOD * ((A1 + A0 + Am1) % MOD) % MOD;
        ll P = N0 * A0 % MOD * Beven % MOD;
        L = L * zf % MOD; R = R * zf % MOD; Nn = Nn * zf % MOD; P = P * zf % MOD;
        printf("%lld %lld %lld %lld\n", L, R, Nn, P);
    }
    return 0;
}
