#include <bits/stdc++.h>
using namespace std;

// Li Chao tree for max of lines y = a*x + b, over compressed query points.
// Buying on day j gives tickets whose value on day i is
//   a_j * A_i + b_j * B_i, with
//   a_j = dp[j] * R_j / (R_j * A_j + B_j),
//   b_j = dp[j]       / (R_j * A_j + B_j).
// Dividing by B_i and using x_i = A_i / B_i turns this into a 1D line query.

struct Line {
    double a, b;
    double eval(double x) const { return a * x + b; }
};

int n;
vector<double> xs;
vector<Line> tree;
vector<bool> has;

void insert(int node, int l, int r, Line nw) {
    if (!has[node]) { tree[node] = nw; has[node] = true; return; }
    int mid = (l + r) >> 1;
    bool left = nw.eval(xs[l]) > tree[node].eval(xs[l]);
    bool middle = nw.eval(xs[mid]) > tree[node].eval(xs[mid]);
    bool right = nw.eval(xs[r]) > tree[node].eval(xs[r]);
    if (middle) swap(tree[node], nw);
    if (l == r) return;
    if (left != middle) insert(node << 1, l, mid, nw);
    else if (right != middle) insert(node << 1 | 1, mid + 1, r, nw);
}

double query(int node, int l, int r, int idx) {
    double res = -1e100;
    if (has[node]) res = tree[node].eval(xs[idx]);
    if (l == r) return res;
    int mid = (l + r) >> 1;
    if (idx <= mid) res = max(res, query(node << 1, l, mid, idx));
    else res = max(res, query(node << 1 | 1, mid + 1, r, idx));
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    double S;
    cin >> n >> S;
    vector<double> A(n), B(n), R(n), x(n);
    for (int i = 0; i < n; ++i) {
        cin >> A[i] >> B[i] >> R[i];
        x[i] = A[i] / B[i];
        xs.push_back(x[i]);
    }
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end(), [](double p, double q) {
        return fabs(p - q) < 1e-12;
    }), xs.end());
    int m = (int)xs.size();
    tree.assign(4 * m + 5, {0.0, 0.0});
    has.assign(4 * m + 5, false);

    double dp = S;
    for (int i = 0; i < n; ++i) {
        int idx = lower_bound(xs.begin(), xs.end(), x[i]) - xs.begin();
        double best = query(1, 0, m - 1, idx);
        if (best > -1e90) dp = max(dp, best * B[i]);
        double denom = R[i] * A[i] + B[i];
        Line ln{dp * R[i] / denom, dp / denom};
        insert(1, 0, m - 1, ln);
    }
    cout << fixed << setprecision(3) << dp << "\n";
    return 0;
}
