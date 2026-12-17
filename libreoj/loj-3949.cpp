#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
static const ll INV2 = 500000004LL;

struct Node {
    ll f0;   // sum of eaten day numbers when entering node with 0 hay (mod MOD)
    ll E;    // number of holes (uneaten days) when entering with 0 hay
    ll sh;   // sum of hole day numbers (mod MOD)
    ll K;    // outgoing hay when entering with 0 hay
    ll off;  // how many leading holes of right child are filled by left child's outgoing hay
    ll rem;  // sum (mod MOD) of those filled holes
};

int k;
vector<ll> xs, lens;
vector<ll> bcnt;       // current b at each compressed day
vector<ll> holeStart;  // for each leaf: first hole day
vector<Node> tr;

inline ll norm(ll x) { x %= MOD; if (x < 0) x += MOD; return x; }

ll arithSum(ll first, ll cnt) {
    if (cnt <= 0) return 0;
    ll a = first % MOD;
    ll b = (first + cnt - 1) % MOD;
    ll c = cnt % MOD;
    return (((a + b) % MOD) * c % MOD) * INV2 % MOD;
}

// sum of first k hole-days of node (0 <= k <= E)
ll prefixHoles(int node, int l, int r, ll kk) {
    if (kk <= 0) return 0;
    if (kk >= tr[node].E) return tr[node].sh;
    if (l == r) {
        return arithSum(holeStart[l], kk);
    }
    int lc = node << 1, rc = lc | 1;
    int mid = (l + r) >> 1;
    if (kk <= tr[lc].E) return prefixHoles(lc, l, mid, kk);
    ll res = tr[lc].sh - tr[node].rem + prefixHoles(rc, mid + 1, r, tr[node].off + kk - tr[lc].E);
    return norm(res);
}

void setLeaf(int node, int idx) {
    ll d = xs[idx];
    ll L = lens[idx];
    ll b = bcnt[idx];
    ll eaten = b < L ? b : L;
    tr[node].f0 = arithSum(d, eaten);
    tr[node].E = L - eaten;
    tr[node].sh = arithSum(d + eaten, L - eaten);
    tr[node].K = b > L ? b - L : 0;
    tr[node].off = 0;
    tr[node].rem = 0;
    holeStart[idx] = d + eaten;
}

void pull(int node, int l, int r) {
    int lc = node << 1, rc = lc | 1;
    int mid = (l + r) >> 1;
    ll off = min(tr[lc].K, tr[rc].E);
    ll rem = prefixHoles(rc, mid + 1, r, off);
    tr[node].off = off;
    tr[node].rem = rem;
    tr[node].f0 = norm(tr[lc].f0 + tr[rc].f0 + rem);
    tr[node].E = tr[lc].E + tr[rc].E - off;
    tr[node].sh = norm(tr[lc].sh + tr[rc].sh - rem);
    tr[node].K = tr[rc].K + max(0LL, tr[lc].K - tr[rc].E);
}

void build(int node, int l, int r) {
    if (l == r) { setLeaf(node, l); return; }
    int mid = (l + r) >> 1;
    build(node << 1, l, mid);
    build(node << 1 | 1, mid + 1, r);
    pull(node, l, r);
}

void update(int node, int l, int r, int pos) {
    if (l == r) { setLeaf(node, l); return; }
    int mid = (l + r) >> 1;
    if (pos <= mid) update(node << 1, l, mid, pos);
    else update(node << 1 | 1, mid + 1, r, pos);
    pull(node, l, r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int U;
    if (!(cin >> U)) return 0;
    vector<pair<ll, ll> > qs(U);
    vector<ll> all;
    for (int i = 0; i < U; i++) {
        ll d, b;
        cin >> d >> b;
        qs[i] = make_pair(d, b);
        all.push_back(d);
    }
    sort(all.begin(), all.end());
    all.erase(unique(all.begin(), all.end()), all.end());
    k = (int)all.size();
    xs = all;
    lens.assign(k, 0);
    for (int i = 0; i + 1 < k; i++) lens[i] = xs[i + 1] - xs[i];
    // total hay ever present is at most k * 1e9 <= 1e14
    lens[k - 1] = 100000000000005LL;
    bcnt.assign(k, 0);
    holeStart.assign(k, 0);
    tr.assign(4 * k + 5, Node());
    build(1, 0, k - 1);
    for (int i = 0; i < U; i++) {
        int pos = (int)(lower_bound(xs.begin(), xs.end(), qs[i].first) - xs.begin());
        bcnt[pos] = qs[i].second;
        update(1, 0, k - 1, pos);
        ll ans = tr[1].f0;
        if (ans < 0) ans += MOD;
        cout << ans << '\n';
    }
    return 0;
}
