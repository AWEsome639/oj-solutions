#include <bits/stdc++.h>
using namespace std;

// Dynamic conditioning on a two-state Markov chain.
// A segment tree stores, for every interval, the 2x2 transition matrix P and
// the joint-expectation table G: G[a][b] = E[#ones in interval, end=b | start=a].
// Observations split the chain into independent blocks; each block's expected
// number of wins is obtained from the segment tree, and add/del only updates
// the one or two affected blocks.

struct Node {
    double P[2][2];
    double G[2][2];
    Node() {
        for (int a = 0; a < 2; ++a)
            for (int b = 0; b < 2; ++b) {
                P[a][b] = 0.0;
                G[a][b] = 0.0;
            }
    }
};

Node combine(const Node& L, const Node& R) {
    Node res;
    for (int a = 0; a < 2; ++a) {
        for (int c = 0; c < 2; ++c) {
            double p = 0.0, g = 0.0;
            for (int b = 0; b < 2; ++b) {
                p += L.P[a][b] * R.P[b][c];
                g += L.G[a][b] * R.P[b][c] + L.P[a][b] * R.G[b][c];
            }
            res.P[a][c] = p;
            res.G[a][c] = g;
        }
    }
    return res;
}

const int MAXN = 200005;
int n, m;
double p1;
double transP[MAXN], transQ[MAXN];

Node seg[4 * MAXN];

void build(int node, int l, int r) {
    if (l == r) {
        seg[node].P[0][0] = 1.0 - transQ[l];
        seg[node].P[0][1] = transQ[l];
        seg[node].P[1][0] = 1.0 - transP[l];
        seg[node].P[1][1] = transP[l];
        for (int a = 0; a < 2; ++a)
            for (int b = 0; b < 2; ++b)
                seg[node].G[a][b] = seg[node].P[a][b] * b;
        return;
    }
    int mid = (l + r) >> 1;
    build(node << 1, l, mid);
    build(node << 1 | 1, mid + 1, r);
    seg[node] = combine(seg[node << 1], seg[node << 1 | 1]);
}

Node query(int node, int l, int r, int ql, int qr) {
    Node identity;
    identity.P[0][0] = identity.P[1][1] = 1.0;
    if (ql > r || qr < l) return identity;
    if (ql <= l && r <= qr) return seg[node];
    int mid = (l + r) >> 1;
    return combine(query(node << 1, l, mid, ql, qr),
                   query(node << 1 | 1, mid + 1, r, ql, qr));
}

set<int> obs;
int obsVal[MAXN];

Node rangeQuery(int ql, int qr) {
    Node identity;
    identity.P[0][0] = identity.P[1][1] = 1.0;
    if (ql > qr) return identity;
    return query(1, 2, n, ql, qr);
}

double blockE(int l, int r) {
    if (l == -1 && r == -1) {
        Node nd = rangeQuery(2, n);
        double e = p1;
        for (int a = 0; a < 2; ++a)
            for (int b = 0; b < 2; ++b)
                e += (a == 1 ? p1 : 1.0 - p1) * nd.G[a][b];
        return e;
    }
    if (l == -1) {
        if (r == 1) return 0.0;
        Node nd = rangeQuery(2, r);
        int b = obsVal[r];
        double num = 0.0, den = 0.0, post1 = 0.0;
        for (int a = 0; a < 2; ++a) {
            double pi = (a == 1 ? p1 : 1.0 - p1);
            num += pi * nd.G[a][b];
            den += pi * nd.P[a][b];
            if (a == 1) post1 += pi * nd.P[a][b];
        }
        return post1 / den + num / den;
    }
    if (r == -1) {
        Node nd = rangeQuery(l + 1, n);
        int a = obsVal[l];
        double e = 0.0;
        for (int b = 0; b < 2; ++b) e += nd.G[a][b];
        return e;
    }
    Node nd = rangeQuery(l + 1, r);
    int a = obsVal[l], b = obsVal[r];
    return nd.G[a][b] / nd.P[a][b];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string type;
    cin >> n >> m >> type;
    cin >> p1;
    for (int i = 2; i <= n; ++i) cin >> transP[i] >> transQ[i];

    if (n >= 2) build(1, 2, n);

    double total = blockE(-1, -1);
    int fixedOnes = 0;

    cout << fixed << setprecision(6);
    while (m--) {
        string op;
        cin >> op;
        if (op == "add") {
            int i, c;
            cin >> i >> c;
            auto it = obs.lower_bound(i);
            int s = (it != obs.end()) ? *it : -1;
            int p = (it != obs.begin()) ? *prev(it) : -1;
            obsVal[i] = c;
            if (p == -1) {
                if (s != -1) total -= blockE(-1, s);
                else total -= blockE(-1, -1);
            } else {
                total -= blockE(p, s == -1 ? -1 : s);
            }
            if (p != -1) total += blockE(p, i);
            else total += blockE(-1, i);
            if (s != -1) total += blockE(i, s);
            else total += blockE(i, -1);
            obs.insert(i);
            fixedOnes += c;
        } else {
            int i;
            cin >> i;
            auto it = obs.find(i);
            int s = (next(it) != obs.end()) ? *next(it) : -1;
            int p = (it != obs.begin()) ? *prev(it) : -1;
            if (p != -1) total -= blockE(p, i);
            else total -= blockE(-1, i);
            if (s != -1) total -= blockE(i, s);
            else total -= blockE(i, -1);
            if (p == -1) {
                if (s != -1) total += blockE(-1, s);
                else total += blockE(-1, -1);
            } else {
                total += blockE(p, s == -1 ? -1 : s);
            }
            fixedOnes -= obsVal[i];
            obs.erase(it);
        }
        cout << fixedOnes + total << '\n';
    }
    return 0;
}
