#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;

ll gcdll(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }

void exgcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) { x = 1; y = 0; return; }
    exgcd(b, a % b, y, x);
    y -= a / b * x;
}

static inline i128 abs128(i128 x) { return x < 0 ? -x : x; }

struct Elem {
    ll d;
};

ll A, B;
ll U, V; // A*U + B*V = 1? Actually A*u+B*v=1
vector<ll> dvals;
vector<ll> t0arr;

static inline i128 costAt(ll d, ll t) {
    i128 x = (i128)U * d + (i128)t * B;
    i128 y = (i128)V * d - (i128)t * A;
    return abs128(x) + abs128(y);
}

long long floorDiv128(i128 a, i128 b) { // b>0
    i128 q = a / b;
    i128 r = a % b;
    if (r < 0) q--;
    return (long long)q;
}

static inline ll deltaLeft(ll d, ll t) {
    // cost(t-1) - cost(t)
    i128 c0 = costAt(d, t);
    i128 c1 = costAt(d, t - 1);
    return (ll)(c1 - c0);
}
static inline ll deltaRight(ll d, ll t) {
    i128 c0 = costAt(d, t);
    i128 c1 = costAt(d, t + 1);
    return (ll)(c1 - c0);
}

void print128(i128 x) {
    if (x == 0) { printf("0\n"); return; }
    if (x < 0) { putchar('-'); x = -x; }
    string s;
    while (x > 0) { s.push_back('0' + (int)(x % 10)); x /= 10; }
    reverse(s.begin(), s.end());
    printf("%s\n", s.c_str());
}

int main() {
    int n;
    ll a, b;
    if (scanf("%d %lld %lld", &n, &a, &b) != 3) return 0;
    vector<ll> h(n + 2, 0);
    for (int i = 1; i <= n; i++) scanf("%lld", &h[i]);
    ll g = gcdll(a, b);
    vector<ll> dif(n + 2);
    dif[1] = h[1];
    for (int i = 2; i <= n; i++) dif[i] = h[i] - h[i - 1];
    dif[n + 1] = -h[n];
    for (int i = 1; i <= n + 1; i++) {
        if (dif[i] % g != 0) { printf("-1\n"); return 0; }
        dif[i] /= g;
    }
    A = a / g; B = b / g;
    exgcd(A, B, U, V); // A*U + B*V = 1 (gcd = 1)
    // Note: solution x = U*d + t*B, y = V*d - t*A, with parameter t.
    int m = n + 1;
    vector<ll> dv(m);
    for (int i = 0; i < m; i++) dv[i] = dif[i + 1];
    t0arr.resize(m);
    i128 totalCost = 0;
    ll sumT = 0;
    vector<ll> cuts;
    cuts.reserve(16);
    for (int idx = 0; idx < m; idx++) {
        ll d = dv[idx];
        // Minimize cost over integer t near breakpoints
        ll q1 = floorDiv128(-(i128)U * d, B);
        ll q2 = floorDiv128((i128)V * d, A);
        ll bestT = q1;
        i128 bestC = costAt(d, bestT);
        for (int e = -2; e <= 3; e++) {
            ll cands[2] = {q1 + e, q2 + e};
            for (int z = 0; z < 2; z++) {
                ll t = cands[z];
                i128 c = costAt(d, t);
                if (c < bestC) { bestC = c; bestT = t; }
            }
        }
        t0arr[idx] = bestT;
        sumT += bestT;
        totalCost += bestC;
    }
    if (sumT != 0) {
        int dir = (sumT > 0) ? -1 : 1; // need steps in direction dir in t per unit
        ll need = sumT > 0 ? sumT : -sumT;
        vector<pair<ll, ll> > chunks;
        chunks.reserve((size_t)m * 10);
        for (int idx = 0; idx < m; idx++) {
            ll d = dv[idx];
            ll t00 = t0arr[idx];
            ll q1 = floorDiv128(-(i128)U * d, B);
            ll q2 = floorDiv128((i128)V * d, A);
            cuts.clear();
            for (int off = -2; off <= 3; off++) { cuts.push_back(q1 + off); cuts.push_back(q2 + off); }
            sort(cuts.begin(), cuts.end());
            cuts.erase(unique(cuts.begin(), cuts.end()), cuts.end());
            int nc = cuts.size();
            // produce pieces covering all integer t
            // left tail, singles and gaps, right tail
            vector<pair<ll,ll> > pieces; // [lo,hi] with LLONG limits sentinels
            const ll FINF = (ll)4e18;
            pieces.push_back(make_pair(-FINF, cuts[0] - 1));
            for (int i = 0; i < nc; i++) {
                pieces.push_back(make_pair(cuts[i], cuts[i]));
                if (i + 1 < nc && cuts[i] + 1 <= cuts[i + 1] - 1)
                    pieces.push_back(make_pair(cuts[i] + 1, cuts[i + 1] - 1));
            }
            pieces.push_back(make_pair(cuts[nc - 1] + 1, FINF));
            for (size_t j = 0; j < pieces.size(); j++) {
                ll lo = pieces[j].first, hi = pieces[j].second;
                if (dir < 0) {
                    // t descending from t00
                    if (lo > t00) continue;
                    ll newHi = min(hi, t00);
                    if (newHi < lo) continue;
                    ll cnt;
                    if (lo == -FINF) cnt = need; // clamp later
                    else cnt = newHi - lo + 1;
                    if (cnt <= 0) continue;
                    if (cnt > need) cnt = need;
                    ll repT = max(lo, min(newHi, lo + 1));
                    if (lo == -FINF) repT = newHi;
                    // Any t in the piece (<= t00) works; choose newHi
                    repT = newHi;
                    ll delta = deltaLeft(d, repT);
                    if (cnt > 0) chunks.push_back(make_pair(delta, cnt));
                } else {
                    if (hi < t00) continue;
                    ll newLo = max(lo, t00);
                    if (newLo > hi) continue;
                    ll cnt;
                    if (hi == FINF) cnt = need;
                    else cnt = hi - newLo + 1;
                    if (cnt <= 0) continue;
                    if (cnt > need) cnt = need;
                    ll repT = newLo;
                    ll delta = deltaRight(d, repT);
                    if (cnt > 0) chunks.push_back(make_pair(delta, cnt));
                }
            }
        }
        sort(chunks.begin(), chunks.end());
        for (size_t i = 0; i < chunks.size() && need > 0; i++) {
            ll take = min(need, chunks[i].second);
            totalCost += (i128)chunks[i].first * take;
            need -= take;
        }
        if (need != 0) { /* should not happen */ }
    }
    print128(totalCost / 2);
    return 0;
}
