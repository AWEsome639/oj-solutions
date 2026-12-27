#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long val;
    int start;
    int L, R, pos;
    bool operator<(const Node& other) const {
        return val < other.val;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k, l, r;
    cin >> n >> k >> l >> r;

    vector<long long> a(n + 1);
    vector<long long> pref(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        pref[i] = pref[i - 1] + a[i];
    }

    // Sparse table for RMQ: store index of max pref in range
    int LOG = 20;
    vector<vector<int>> st(LOG, vector<int>(n + 1));
    for (int i = 0; i <= n; ++i) st[0][i] = i;
    for (int j = 1; j < LOG; ++j) {
        for (int i = 0; i + (1 << j) - 1 <= n; ++i) {
            int x = st[j - 1][i];
            int y = st[j - 1][i + (1 << (j - 1))];
            st[j][i] = (pref[x] >= pref[y]) ? x : y;
        }
    }

    auto query_max = [&](int L, int R) -> int {
        if (L > R) return -1;
        int len = R - L + 1;
        int kk = 31 - __builtin_clz(len); // floor(log2(len))
        int x = st[kk][L];
        int y = st[kk][R - (1 << kk) + 1];
        return (pref[x] >= pref[y]) ? x : y;
    };

    priority_queue<Node> pq;

    auto push_candidate = [&](int start, int L, int R) {
        if (L > R) return;
        int pos = query_max(L, R);
        long long val = pref[pos] - pref[start - 1];
        pq.push({val, start, L, R, pos});
    };

    for (int i = 1; i <= n; ++i) {
        int left = i + l - 1;
        if (left > n) break;
        int right = min(n, i + r - 1);
        push_candidate(i, left, right);
    }

    long long ans = 0;
    for (int cnt = 0; cnt < k; ++cnt) {
        Node cur = pq.top();
        pq.pop();
        ans += cur.val;

        int start = cur.start;
        int L = cur.L;
        int R = cur.R;
        int pos = cur.pos;

        // left part
        if (L <= pos - 1) {
            push_candidate(start, L, pos - 1);
        }
        // right part
        if (pos + 1 <= R) {
            push_candidate(start, pos + 1, R);
        }
    }

    cout << ans << '\n';
    return 0;
}
