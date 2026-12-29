#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll LIMIT = 1000000000LL;
struct Node {
    int cnt;      // number of available dice in segment
    ll prod;      // product of available values mod M (1 if none)
    ll maxVal;    // max value among available, -1 if none
    ll mul;       // lazy multiply applied to available values
    bool hasSet;
    ll setVal;
};
struct SegTree {
    int n;
    ll mod;
    vector<Node> tr;
    vector<int> segLen;
    SegTree(int n_, ll mod_) : n(n_), mod(mod_) {
        tr.resize(4 * n + 5);
        segLen.resize(4 * n + 5);
        build(1, 0, n - 1);
    }
    ll powmod(ll a, int e) {
        ll r = 1 % mod;
        a %= mod;
        while (e > 0) {
            if (e & 1) r = (ll)((__int128)r * a % mod);
            a = (ll)((__int128)a * a % mod);
            e >>= 1;
        }
        return r;
    }
    void build(int idx, int l, int r) {
        segLen[idx] = r - l + 1;
        tr[idx].cnt = segLen[idx];
        tr[idx].maxVal = 1;
        tr[idx].prod = 1 % mod;
        tr[idx].mul = 1;
        tr[idx].hasSet = false;
        tr[idx].setVal = 0;
        if (l == r) return;
        int mid = (l + r) >> 1;
        build(idx << 1, l, mid);
        build(idx << 1 | 1, mid + 1, r);
    }
    void applySet(int idx, ll v) {
        Node &nd = tr[idx];
        nd.cnt = segLen[idx];
        nd.maxVal = v;
        nd.prod = powmod(v, segLen[idx]);
        nd.hasSet = true;
        nd.setVal = v;
        nd.mul = 1;
    }
    void applyMul(int idx, ll c) {
        Node &nd = tr[idx];
        if (nd.cnt == 0) return;
        if (nd.maxVal == 0) return; // all available values are 0, multiplying keeps 0
        nd.maxVal *= c;
        nd.prod = (ll)((__int128)nd.prod * powmod(c, nd.cnt) % mod);
        if (nd.hasSet) {
            nd.setVal *= c;
        } else {
            nd.mul *= c;
        }
    }
    void push(int idx) {
        Node &nd = tr[idx];
        if (segLen[idx] == 1) { nd.hasSet = false; nd.mul = 1; return; }
        if (nd.hasSet) {
            applySet(idx << 1, nd.setVal);
            applySet(idx << 1 | 1, nd.setVal);
            nd.hasSet = false;
        }
        if (nd.mul != 1) {
            applyMul(idx << 1, nd.mul);
            applyMul(idx << 1 | 1, nd.mul);
            nd.mul = 1;
        }
    }
    void pull(int idx) {
        Node &a = tr[idx << 1], &b = tr[idx << 1 | 1], &nd = tr[idx];
        nd.cnt = a.cnt + b.cnt;
        nd.prod = (ll)((__int128)a.prod * b.prod % mod);
        nd.maxVal = max(a.maxVal, b.maxVal);
        nd.hasSet = false;
        nd.mul = 1;
    }
    void pointSet(int idx, int l, int r, int pos, ll v) {
        if (l == r) {
            Node &nd = tr[idx];
            nd.cnt = 1;
            nd.maxVal = v;
            nd.prod = v % mod;
            nd.hasSet = false; // leaf no children; no pending needed
            nd.mul = 1;
            return;
        }
        push(idx);
        int mid = (l + r) >> 1;
        if (pos <= mid) pointSet(idx << 1, l, mid, pos, v);
        else pointSet(idx << 1 | 1, mid + 1, r, pos, v);
        pull(idx);
    }
    void pointSet(int pos, ll v) { pointSet(1, 0, n - 1, pos, v); }
    void mulAll(int idx, int l, int r, ll c) {
        Node &nd = tr[idx];
        if (nd.cnt == 0) return;
        if (nd.maxVal * c <= LIMIT) { // safe since maxVal<=1e9, c<=1e9? maxVal*c may overflow ll? 1e18 ok within 9e18
            applyMul(idx, c);
            return;
        }
        if (l == r) {
            // this die overflows -> unavailable
            nd.cnt = 0;
            nd.maxVal = -1;
            nd.prod = 1 % mod;
            nd.hasSet = false;
            nd.mul = 1;
            return;
        }
        push(idx);
        int mid = (l + r) >> 1;
        mulAll(idx << 1, l, mid, c);
        mulAll(idx << 1 | 1, mid + 1, r, c);
        pull(idx);
    }
    void mulAll(ll c) {
        if (c == 1) return;
        if (c == 0) { applySet(1, 0); return; }
        mulAll(1, 0, n - 1, c);
    }
    pair<int,ll> query(int idx, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return make_pair(tr[idx].cnt, tr[idx].prod);
        push(idx);
        int mid = (l + r) >> 1;
        int cnt = 0; ll prod = 1 % mod;
        if (ql <= mid) {
            pair<int,ll> a = query(idx << 1, l, mid, ql, qr);
            cnt += a.first; prod = (ll)((__int128)prod * a.second % mod);
        }
        if (qr > mid) {
            pair<int,ll> b = query(idx << 1 | 1, mid + 1, r, ql, qr);
            cnt += b.first; prod = (ll)((__int128)prod * b.second % mod);
        }
        return make_pair(cnt, prod);
    }
    pair<int,ll> query(int l, int r) { return query(1, 0, n - 1, l, r); }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int R, N;
    ll M;
    if (!(cin >> R >> N >> M)) return 0;
    SegTree st(N, M);
    ll posA = 0, posB = 0;
    for (int t = 0; t < R; t++) {
        int d, a, b;
        ll v;
        cin >> d >> v >> a >> b;
        st.pointSet(d, v);
        pair<int,ll> q = st.query(a, b);
        ll move = (q.first == 0) ? 1 : q.second;
        if (t % 2 == 0) posA = (posA + move) % M;
        else posB = (posB + move) % M;
        ll cur = (t % 2 == 0) ? posA : posB;
        cout << cur << '\n';
        if (posA == posB) {
            st.mulAll(posA);
        }
    }
    return 0;
}
