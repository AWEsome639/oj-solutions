#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Node {
    int l, r;
    ll col;
    bool operator<(const Node& o) const { return l < o.l; }
};

set<Node> odt;

set<Node>::iterator split(int pos) {
    auto it = odt.lower_bound(Node{pos, 0, 0});
    if (it != odt.end() && it->l == pos) return it;
    --it;
    int l = it->l, r = it->r; ll c = it->col;
    odt.erase(it);
    odt.insert(Node{l, pos - 1, c});
    return odt.insert(Node{pos, r, c}).first;
}

void assign(int l, int r, ll x) {
    auto itr = split(l);
    auto jtr = split(r + 1);
    odt.erase(itr, jtr);
    odt.insert(Node{l, r, x});
}

int query(int l, int r) {
    auto itr = split(l);
    auto jtr = split(r + 1);
    unordered_set<ll> seen;
    for (auto it = itr; it != jtr; ++it) seen.insert(it->col);
    return (int)seen.size();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) {
        ll x; cin >> x;
        odt.insert(Node{i, i, x});
    }
    while (m--) {
        int op, l, r;
        cin >> op >> l >> r;
        if (op == 1) {
            ll x; cin >> x;
            assign(l, r, x);
        } else {
            cout << query(l, r) << "\n";
        }
    }
    return 0;
}
// Time: O((n+m) log n + q*blocks), Memory: O(n)
