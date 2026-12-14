#include <bits/stdc++.h>
// 2142: range a_i <- c^{a_i}, range sum mod p. Extended Euler + segment tree.
using namespace std;

typedef long long ll;

int n, m;
ll p, c;
vector<ll> modv;   // phi chain: modv[0]=p, ..., until 1
int K;             // max useful iterations
vector<ll> L;      // L[d]: smallest e with c^e >= modv[d]

int phi(int x) {
    int res = x;
    for (int i = 2; (ll)i * i <= x; i++) {
        if (x % i == 0) {
            while (x % i == 0) x /= i;
            res = res / i * (i - 1);
        }
    }
    if (x > 1) res = res / x * (x - 1);
    return res;
}

// split-table fast power of base c for each modulus level
const int B = 10000;
vector<vector<ll>> pw1, pw2;
void buildPow() {
    int D = modv.size();
    pw1.assign(D, vector<ll>(B));
    pw2.assign(D, vector<ll>(B + 1));
    for (int d = 0; d < D; d++) {
        pw1[d][0] = 1 % modv[d];
        for (int e = 1; e < B; e++) pw1[d][e] = pw1[d][e - 1] * c % modv[d];
        pw2[d][0] = 1 % modv[d];
        ll step = pw1[d][B - 1] * c % modv[d]; // c^B
        for (int q = 1; q <= B; q++) pw2[d][q] = pw2[d][q - 1] * step % modv[d];
    }
}
ll powc(int d, ll e) {
    if (modv[d] == 1) return 0;
    return pw1[d][e % B] * pw2[d][e / B] % modv[d];
}

// tower(x, t, d): value of x after t powers c, modulo modv[d]; flag >= modv[d]
pair<ll, bool> tower(ll x, int t, int d, vector<vector<pair<ll,bool>>>& memo) {
    if (modv[d] == 1) return {0, true};
    if (t == 0) return {x % modv[d], x >= modv[d]};
    if (memo[t][d].first >= 0) return memo[t][d];
    auto ir = tower(x, t - 1, d + 1, memo);
    ll exp = ir.first + (ir.second ? modv[d + 1] : 0);
    ll res = powc(d, exp);
    bool nbig;
    if (c == 1) nbig = (1 >= modv[d]);
    else if (ir.second) nbig = true; // once big, stays big (standard heuristic)
    else nbig = (ir.first >= L[d]);
    return memo[t][d] = {res, nbig};
}

vector<vector<ll>> val; // val[i][t]: a_i after t iterations mod p

// segment tree
vector<ll> segSum;
vector<int> segCnt;
vector<char> segDone;

void build(int node, int l, int r) {
    if (l == r) {
        segSum[node] = val[l][0] % p;
        segCnt[node] = 0;
        segDone[node] = (K == 0);
        return;
    }
    int mid = (l + r) / 2;
    build(node * 2, l, mid);
    build(node * 2 + 1, mid + 1, r);
    segSum[node] = (segSum[node * 2] + segSum[node * 2 + 1]) % p;
    segDone[node] = segDone[node * 2] && segDone[node * 2 + 1];
}

void modify(int node, int l, int r, int ql, int qr) {
    if (segDone[node]) return;
    if (ql <= l && r <= qr && l == r) {
        segCnt[node]++;
        int t = min(segCnt[node], K);
        segSum[node] = val[l][t] % p;
        if (segCnt[node] >= K) segDone[node] = 1;
        return;
    }
    int mid = (l + r) / 2;
    if (ql <= mid) modify(node * 2, l, mid, ql, qr);
    if (qr > mid) modify(node * 2 + 1, mid + 1, r, ql, qr);
    segSum[node] = (segSum[node * 2] + segSum[node * 2 + 1]) % p;
    segDone[node] = segDone[node * 2] && segDone[node * 2 + 1];
}

ll query(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return segSum[node];
    int mid = (l + r) / 2;
    ll res = 0;
    if (ql <= mid) res += query(node * 2, l, mid, ql, qr);
    if (qr > mid) res += query(node * 2 + 1, mid + 1, r, ql, qr);
    return res % p;
}

int main() {
    scanf("%d %d %lld %lld", &n, &m, &p, &c);
    vector<ll> a(n + 1);
    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);

    modv.push_back(p);
    while (modv.back() != 1) modv.push_back(phi((int)modv.back()));
    K = (int)modv.size();

    // threshold L[d]
    L.assign(modv.size(), 0);
    for (int d = 0; d < (int)modv.size(); d++) {
        if (modv[d] == 1) { L[d] = 0; continue; }
        ll cur = 1, e = 0;
        while (cur < modv[d] && e < 60) { cur *= c; e++; }
        L[d] = e;
    }

    buildPow();

    val.assign(n + 1, vector<ll>(K + 1));
    for (int i = 1; i <= n; i++) {
        vector<vector<pair<ll,bool>>> memo(K + 1, vector<pair<ll,bool>>(K + 1, {-1, false}));
        for (int t = 0; t <= K; t++) {
            auto pr = tower(a[i], t, 0, memo);
            val[i][t] = pr.first;
        }
    }

    segSum.assign(4 * n + 5, 0);
    segCnt.assign(4 * n + 5, 0);
    segDone.assign(4 * n + 5, 0);
    build(1, 1, n);

    while (m--) {
        int op, l, r;
        scanf("%d %d %d", &op, &l, &r);
        if (op == 0) modify(1, 1, n, l, r);
        else printf("%lld\n", query(1, 1, n, l, r) % p);
    }
    return 0;
}
