#include <bits/stdc++.h>
using namespace std;

struct Point {
    int x, y, idx;
};

int n;
vector<Point> pts;
vector<int> ys;
vector<int> dp;
vector<int> bit;

void bit_update(int pos, int val) {
    for (int i = pos; i <= n; i += i & -i) {
        bit[i] = max(bit[i], val);
    }
}

int bit_query(int pos) {
    int res = 0;
    for (int i = pos; i > 0; i -= i & -i) {
        res = max(res, bit[i]);
    }
    return res;
}

void bit_clear(int pos) {
    for (int i = pos; i <= n; i += i & -i) {
        bit[i] = 0;
    }
}

void cdq(int l, int r) {
    if (l == r) {
        dp[l] = max(dp[l], 1);
        return;
    }
    int mid = (l + r) / 2;
    cdq(l, mid);

    vector<Point> left, right;
    for (int i = l; i <= mid; i++) left.push_back(pts[i]);
    for (int i = mid + 1; i <= r; i++) right.push_back(pts[i]);

    sort(left.begin(), left.end(), [](const Point& a, const Point& b) {
        return a.x < b.x;
    });
    sort(right.begin(), right.end(), [](const Point& a, const Point& b) {
        return a.x < b.x;
    });

    int p = 0;
    vector<int> touched;
    for (auto& q : right) {
        while (p < (int)left.size() && left[p].x < q.x) {
            int pos = left[p].y; // compressed rank
            bit_update(pos, dp[left[p].idx]);
            touched.push_back(pos);
            p++;
        }
        int best = bit_query(q.y - 1);
        if (best > 0) {
            dp[q.idx] = max(dp[q.idx], best + 1);
        }
    }

    for (int pos : touched) {
        bit_clear(pos);
    }

    cdq(mid + 1, r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    pts.resize(n);
    ys.clear();
    for (int i = 0; i < n; i++) {
        cin >> pts[i].x >> pts[i].y;
        pts[i].idx = i;
        ys.push_back(pts[i].y);
    }

    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    for (int i = 0; i < n; i++) {
        pts[i].y = lower_bound(ys.begin(), ys.end(), pts[i].y) - ys.begin() + 1;
    }

    dp.assign(n, 0);
    bit.assign(n + 1, 0);

    cdq(0, n - 1);

    int ans = 0;
    for (int i = 0; i < n; i++) ans = max(ans, dp[i]);
    cout << ans << "\n";

    return 0;
}
