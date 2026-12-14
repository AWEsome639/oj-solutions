#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll NEG = LLONG_MIN / 4;

int p;

struct Node {
    ll w, v;
    vector<ll> dp;
};

vector<Node> F, G; // front stack, back stack

vector<ll> baseDp() {
    vector<ll> d(p, NEG);
    d[0] = 0;
    return d;
}

vector<ll> mergeItem(const vector<ll> &d, ll w, ll v) {
    vector<ll> nd = d;
    int m = (int)((w % p + p) % p);
    for (int r = 0; r < p; r++) {
        if (d[(r - m + p) % p] != NEG)
            nd[r] = max(nd[r], d[(r - m + p) % p] + v);
    }
    return nd;
}

void pushFront(ll w, ll v) {
    const vector<ll> &cur = F.empty() ? baseDp() : F.back().dp;
    Node n;
    n.w = w; n.v = v;
    n.dp = mergeItem(cur, w, v);
    F.push_back(move(n));
}

void pushBack(ll w, ll v) {
    const vector<ll> &cur = G.empty() ? baseDp() : G.back().dp;
    Node n;
    n.w = w; n.v = v;
    n.dp = mergeItem(cur, w, v);
    G.push_back(move(n));
}

void transfer() {
    if (!F.empty()) return;
    // G top is deque tail; move to F so F top is deque head.
    vector<Node> rev;
    while (!G.empty()) {
        rev.push_back(move(G.back()));
        G.pop_back();
    }
    // rev[0] = tail, rev.back() = head; F bottom->top = tail->head
    vector<ll> d = baseDp();
    for (int i = 0; i < (int)rev.size(); i++) {
        d = mergeItem(d, rev[i].w, rev[i].v);
        Node n;
        n.w = rev[i].w; n.v = rev[i].v;
        n.dp = d;
        F.push_back(move(n));
    }
}

void popFront() {
    transfer();
    F.pop_back();
}

void popBack() {
    if (G.empty()) {
        // move F to G
        vector<Node> rev;
        while (!F.empty()) {
            rev.push_back(move(F.back()));
            F.pop_back();
        }
        // rev[0] = head, rev.back() = tail; G bottom->top = head->tail
        vector<ll> d = baseDp();
        for (int i = 0; i < (int)rev.size(); i++) {
            d = mergeItem(d, rev[i].w, rev[i].v);
            Node n;
            n.w = rev[i].w; n.v = rev[i].v;
            n.dp = d;
            G.push_back(move(n));
        }
    }
    G.pop_back();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int testId;
    cin >> testId;
    int m;
    cin >> m >> p;
    vector<ll> d0 = baseDp();
    for (int op = 0; op < m; op++) {
        string cmd;
        cin >> cmd;
        if (cmd == "IF") {
            ll w, v; cin >> w >> v;
            pushFront(w, v);
        } else if (cmd == "IG") {
            ll w, v; cin >> w >> v;
            pushBack(w, v);
        } else if (cmd == "DF") {
            popFront();
        } else if (cmd == "DG") {
            popBack();
        } else { // QU
            int l, r; cin >> l >> r;
            const vector<ll> &A = F.empty() ? d0 : F.back().dp;
            const vector<ll> &B = G.empty() ? d0 : G.back().dp;
            ll ans = NEG;
            for (int a = 0; a < p; a++) {
                if (A[a] == NEG) continue;
                for (int b = 0; b < p; b++) {
                    if (B[b] == NEG) continue;
                    int rr = (a + b) % p;
                    if (rr >= l && rr <= r)
                        ans = max(ans, A[a] + B[b]);
                }
            }
            if (ans == NEG) cout << -1 << '\n';
            else cout << ans << '\n';
        }
    }
    return 0;
}
