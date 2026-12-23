#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int n;
    vector<int> mn, lazy;
    static const int INF = 1000000000;

    SegTree(const vector<int>& a) {
        n = (int)a.size() - 1;
        mn.assign(4 * n + 5, 0);
        lazy.assign(4 * n + 5, 0);
        build(1, 1, n, a);
    }

    void build(int node, int l, int r, const vector<int>& a) {
        if (l == r) {
            mn[node] = a[l];
            return;
        }
        int mid = (l + r) >> 1;
        build(node << 1, l, mid, a);
        build(node << 1 | 1, mid + 1, r, a);
        pull(node);
    }

    void pull(int node) {
        mn[node] = min(mn[node << 1], mn[node << 1 | 1]);
    }

    void apply(int node, int val) {
        mn[node] += val;
        lazy[node] += val;
    }

    void push(int node) {
        if (lazy[node] != 0) {
            apply(node << 1, lazy[node]);
            apply(node << 1 | 1, lazy[node]);
            lazy[node] = 0;
        }
    }

    void pointSet(int node, int l, int r, int pos, int val) {
        if (l == r) {
            mn[node] = val;
            lazy[node] = 0;
            return;
        }
        push(node);
        int mid = (l + r) >> 1;
        if (pos <= mid) pointSet(node << 1, l, mid, pos, val);
        else pointSet(node << 1 | 1, mid + 1, r, pos, val);
        pull(node);
    }

    void rangeAdd(int node, int l, int r, int ql, int qr, int val) {
        if (ql <= l && r <= qr) {
            apply(node, val);
            return;
        }
        push(node);
        int mid = (l + r) >> 1;
        if (ql <= mid) rangeAdd(node << 1, l, mid, ql, qr, val);
        if (qr > mid) rangeAdd(node << 1 | 1, mid + 1, r, ql, qr, val);
        pull(node);
    }

    int findRightmostZero(int node, int l, int r) {
        if (l == r) return l;
        push(node);
        int mid = (l + r) >> 1;
        if (mn[node << 1 | 1] == 0)
            return findRightmostZero(node << 1 | 1, mid + 1, r);
        return findRightmostZero(node << 1, l, mid);
    }

    void removePos(int pos) {
        pointSet(1, 1, n, pos, INF);
    }

    void addSuffix(int pos, int val) {
        if (pos <= n) rangeAdd(1, 1, n, pos, n, val);
    }

    int rightmostZero() {
        return findRightmostZero(1, 1, n);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<long long> height(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> height[i];
    }

    vector<int> d(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        int s;
        cin >> s;
        d[i] = (i - 1) - s;
    }

    sort(height.begin() + 1, height.end(), greater<long long>());

    SegTree st(d);
    vector<long long> answer(n + 1, 0);

    int i = 1;
    while (i <= n) {
        int j = i;
        while (j <= n && height[j] == height[i]) {
            ++j;
        }

        for (int t = i; t < j; ++t) {
            int pos = st.rightmostZero();
            answer[pos] = height[i];
            st.removePos(pos);
            st.addSuffix(pos + 1, -1);
        }

        i = j;
    }

    for (int i = 1; i <= n; ++i) {
        cout << answer[i] << '\n';
    }

    return 0;
}
