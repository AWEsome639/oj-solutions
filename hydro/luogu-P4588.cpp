#include <bits/stdc++.h>
using namespace std;

const int MAXQ = 100005;

long long seg[MAXQ * 4];
int q;
long long mod;

void build(int node, int left, int right) {
    seg[node] = 1;
    if (left == right) {
        return;
    }
    int mid = (left + right) >> 1;
    build(node << 1, left, mid);
    build(node << 1 | 1, mid + 1, right);
}

void update(int node, int left, int right, int pos, long long value) {
    if (left == right) {
        seg[node] = value;
        return;
    }

    int mid = (left + right) >> 1;
    if (pos <= mid) {
        update(node << 1, left, mid, pos, value);
    } else {
        update(node << 1 | 1, mid + 1, right, pos, value);
    }

    seg[node] = seg[node << 1] * seg[node << 1 | 1] % mod;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) {
        return 0;
    }

    while (t--) {
        cin >> q >> mod;
        build(1, 1, q);

        for (int i = 1; i <= q; ++i) {
            int op;
            cin >> op;

            if (op == 1) {
                long long m;
                cin >> m;
                update(1, 1, q, i, m % mod);
            } else {
                int pos;
                cin >> pos;
                update(1, 1, q, pos, 1);
            }

            cout << seg[1] << '\n';
        }
    }

    return 0;
}
