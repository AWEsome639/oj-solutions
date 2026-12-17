#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Line {
    ll m, b;
    ll value(ll x) const { return m * x + b; }
};

// Slopes are added in strictly increasing order.
// For a lower hull, adjacent intersection points must decrease.
bool obsolete(const Line &a, const Line &b, const Line &c) {
    return (a.b - b.b) * (c.m - b.m) <= (b.b - c.b) * (b.m - a.m);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<ll> w(n + 1), d(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> w[i] >> d[i];
    }

    vector<ll> W(n + 1, 0), D(n + 2, 0), A(n + 1, 0);

    // D[i] = distance from tree i to the sawmill at the foot.
    for (int i = n; i >= 1; --i) {
        D[i] = D[i + 1] + d[i];
    }

    // W[i] = total weight of trees 1..i.
    // A[i] = cost of sending trees 1..i directly to the foot.
    for (int i = 1; i <= n; ++i) {
        W[i] = W[i - 1] + w[i];
        A[i] = A[i - 1] + w[i] * D[i];
    }

    // For sawmills at i and j (i < j):
    // cost = A[n] - D[j] * W[j] + W[i] * (D[j] - D[i]).
    // Minimize W[i] * D[j] - W[i] * D[i] with lines:
    // y = W[i] * x - W[i] * D[i], queried at x = D[j].
    deque<Line> hull;
    hull.push_back({W[1], -W[1] * D[1]});

    ll answer = (1LL << 62);

    for (int j = 2; j <= n; ++j) {
        ll x = D[j];

        // Queries D[j] are non-increasing, so the best line moves forward.
        while (hull.size() >= 2 && hull[1].value(x) <= hull[0].value(x)) {
            hull.pop_front();
        }

        ll best = hull.front().value(x);
        ll cost = A[n] - D[j] * W[j] + best;
        answer = min(answer, cost);

        Line cur{W[j], -W[j] * D[j]};
        while (hull.size() >= 2 &&
               obsolete(hull[hull.size() - 2], hull[hull.size() - 1], cur)) {
            hull.pop_back();
        }
        hull.push_back(cur);
    }

    cout << answer << '\n';
    return 0;
}
