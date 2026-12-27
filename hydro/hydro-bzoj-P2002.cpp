#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;
int n, m;
int k[MAXN];
int nxt[MAXN], cnt[MAXN];
int block_size, num_blocks;
int block_id[MAXN];

void build_block(int b) {
    int l = b * block_size;
    int r = min(n, l + block_size);
    for (int i = r - 1; i >= l; --i) {
        int to = i + k[i];
        if (to >= n) {
            nxt[i] = n;
            cnt[i] = 1;
        } else if (block_id[to] == b) {
            nxt[i] = nxt[to];
            cnt[i] = cnt[to] + 1;
        } else {
            nxt[i] = to;
            cnt[i] = 1;
        }
    }
}

int query(int x) {
    int ans = 0;
    while (x < n) {
        ans += cnt[x];
        x = nxt[x];
    }
    return ans;
}

void update(int pos, int val) {
    k[pos] = val;
    build_block(block_id[pos]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for (int i = 0; i < n; ++i) cin >> k[i];

    block_size = 450;
    num_blocks = (n + block_size - 1) / block_size;
    for (int i = 0; i < n; ++i) block_id[i] = i / block_size;

    for (int b = 0; b < num_blocks; ++b) build_block(b);

    cin >> m;
    while (m--) {
        int op, x;
        cin >> op >> x;
        if (op == 1) {
            cout << query(x) << '\n';
        } else {
            int val;
            cin >> val;
            update(x, val);
        }
    }

    return 0;
}
