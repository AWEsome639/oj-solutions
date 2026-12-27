#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long h;
    cin >> h;
    long long a, b, c;
    cin >> a >> b >> c;

    long long g = 0;
    g = std::gcd(g, a);
    g = std::gcd(g, b);
    g = std::gcd(g, c);

    a /= g;
    b /= g;
    c /= g;
    long long H = (h - 1) / g;

    long long m = min({a, b, c});
    vector<long long> dist(m, LLONG_MAX);
    dist[0] = 0;
    priority_queue<pair<long long, long long>, vector<pair<long long, long long>>, greater<pair<long long, long long>>> pq;
    pq.push({0, 0});

    vector<long long> coins = {a, b, c};

    while (!pq.empty()) {
        auto [d, r] = pq.top();
        pq.pop();
        if (d != dist[r]) continue;
        for (long long coin : coins) {
            long long nr = (r + coin) % m;
            long long nd = d + coin;
            if (nd < dist[nr]) {
                dist[nr] = nd;
                pq.push({nd, nr});
            }
        }
    }

    long long ans = 0;
    for (long long r = 0; r < m; ++r) {
        if (dist[r] <= H) {
            ans += (H - dist[r]) / m + 1;
        }
    }

    cout << ans << "\n";
    return 0;
}
