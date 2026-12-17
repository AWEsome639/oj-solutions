#include <bits/stdc++.h>
using namespace std;

struct Node {
    int a, b, c;
    int cnt;
    int ans;
};

struct BIT {
    int n;
    vector<int> tree;

    BIT(int n = 0) : n(n), tree(n + 1, 0) {}

    void add(int x, int v) {
        for (; x <= n; x += x & -x) tree[x] += v;
    }

    int sum(int x) {
        int s = 0;
        for (; x > 0; x -= x & -x) s += tree[x];
        return s;
    }
};

vector<Node> p, tmp;
BIT bit;

void cdq(int l, int r) {
    if (l >= r) return;

    int mid = (l + r) >> 1;
    cdq(l, mid);
    cdq(mid + 1, r);

    int i = l;
    for (int j = mid + 1; j <= r; ++j) {
        while (i <= mid && p[i].b <= p[j].b) {
            bit.add(p[i].c, p[i].cnt);
            ++i;
        }
        p[j].ans += bit.sum(p[j].c);
    }

    for (int t = l; t < i; ++t) {
        bit.add(p[t].c, -p[t].cnt);
    }

    int x = l, y = mid + 1, t = 0;
    while (x <= mid && y <= r) {
        if (p[x].b <= p[y].b) tmp[t++] = p[x++];
        else tmp[t++] = p[y++];
    }
    while (x <= mid) tmp[t++] = p[x++];
    while (y <= r) tmp[t++] = p[y++];

    for (int z = 0; z < t; ++z) {
        p[l + z] = tmp[z];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<Node> raw(n);
    for (int i = 0; i < n; ++i) {
        cin >> raw[i].a >> raw[i].b >> raw[i].c;
        raw[i].cnt = 1;
        raw[i].ans = 0;
    }

    sort(raw.begin(), raw.end(), [](const Node &x, const Node &y) {
        if (x.a != y.a) return x.a < y.a;
        if (x.b != y.b) return x.b < y.b;
        return x.c < y.c;
    });

    for (int i = 0; i < n; ++i) {
        if (!p.empty() && p.back().a == raw[i].a &&
            p.back().b == raw[i].b && p.back().c == raw[i].c) {
            ++p.back().cnt;
        } else {
            p.push_back(raw[i]);
        }
    }

    int m = (int)p.size();
    tmp.assign(m, Node());
    bit = BIT(k);

    cdq(0, m - 1);

    vector<int> result(n, 0);
    for (int i = 0; i < m; ++i) {
        int f = p[i].ans + p[i].cnt - 1;
        result[f] += p[i].cnt;
    }

    for (int d = 0; d < n; ++d) {
        cout << result[d] << '\n';
    }

    return 0;
}
