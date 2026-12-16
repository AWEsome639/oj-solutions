#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct HeapNode {
    int val, bag, l, r, dist;
};
static vector<HeapNode> hp;
static int nxtNode[100005];

int newNode(int v, int b) {
    HeapNode x; x.val = v; x.bag = b; x.l = x.r = 0; x.dist = 1;
    hp.push_back(x);
    return (int)hp.size() - 1;
}
// destructive meld, only used while building a bag's own heap
int meldBag(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    if (hp[a].val > hp[b].val) swap(a, b);
    hp[a].r = meldBag(hp[a].r, b);
    if (hp[hp[a].l].dist < hp[hp[a].r].dist) swap(hp[a].l, hp[a].r);
    hp[a].dist = hp[hp[a].r].dist + 1;
    return a;
}
// persistent meld
int meldPersist(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    if (hp[a].val > hp[b].val) swap(a, b);
    HeapNode x = hp[a];
    hp.push_back(x);
    int rt = (int)hp.size() - 1;
    hp[rt].r = meldPersist(hp[a].r, b);
    if (hp[hp[rt].l].dist < hp[hp[rt].r].dist) swap(hp[rt].l, hp[rt].r);
    hp[rt].dist = hp[hp[rt].r].dist + 1;
    return rt;
}

int main() {
    int k, n;
    if (scanf("%d %d", &k, &n) != 2) return 0;
    hp.reserve(4500000);
    HeapNode zero; zero.val = zero.bag = zero.l = zero.r = zero.dist = 0; hp.push_back(zero);
    vector<int> roots(k + 2, 0);
    ll base = 0;
    for (int i = 1; i <= k; i++) {
        int c; scanf("%d", &c);
        vector<int> a(c);
        for (int j = 0; j < c; j++) scanf("%d", &a[j]);
        sort(a.begin(), a.end(), greater<int>());
        base += a[0];
        int root = 0;
        for (int j = 1; j < c; j++) {
            int nd = newNode(a[0] - a[j], i);
            root = meldBag(root, nd);
        }
        roots[i] = root;
    }
    vector<int> H(k + 2, 0);
    for (int i = k; i >= 1; i--) H[i] = meldPersist(roots[i], H[i + 1]);

    // answers: base, then enumerate n-1 deviations
    vector<ll> ans; ans.reserve(n);
    ans.push_back(base);
    if (n >= 2) {
        // min-heap of states (total_loss, node)
        priority_queue<pair<ll,int>, vector<pair<ll,int> >, greater<pair<ll,int> > > pq;
        if (H[1]) pq.push(make_pair((ll)hp[H[1]].val, H[1]));
        while ((int)ans.size() < n && !pq.empty()) {
            pair<ll,int> st = pq.top(); pq.pop();
            ll tot = st.first; int u = st.second;
            ans.push_back(base - tot);
            int ch = hp[u].l;
            if (ch) pq.push(make_pair(tot - hp[u].val + hp[ch].val, ch));
            ch = hp[u].r;
            if (ch) pq.push(make_pair(tot - hp[u].val + hp[ch].val, ch));
            int b = hp[u].bag;
            if (b + 1 <= k && H[b + 1]) {
                int rt = H[b + 1];
                pq.push(make_pair(tot + hp[rt].val, rt));
            }
        }
    }
    string out;
    out.reserve(ans.size() * 12);
    for (int i = 0; i < n; i++) {
        char buf[24]; int len = 0;
        ll v = i < (int)ans.size() ? ans[i] : 0;
        if (v == 0) buf[len++] = '0';
        while (v > 0) { buf[len++] = char('0' + v % 10); v /= 10; }
        for (int q = 0; q < len; q++) out.push_back(buf[len - 1 - q]);
        out.push_back(i + 1 == n ? '\n' : ' ');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
