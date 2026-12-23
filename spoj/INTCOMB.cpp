#include <bits/stdc++.h>
using namespace std;

long long gcdll(long long a, long long b) {
    while (b != 0) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    while (T--) {
        int n;
        cin >> n;

        vector<int> a(n);
        int m = INT_MAX;
        int g = 0;

        for (int i = 0; i < n; ++i) {
            cin >> a[i];
            g = (int)gcdll(g, a[i]);
            if (a[i] < m) m = a[i];
        }

        // If the gcd is greater than 1, infinitely many numbers are impossible.
        if (g != 1) {
            cout << "Infinite\n";
            continue;
        }

        // For each residue modulo m, keep only the smallest coin with that residue.
        vector<int> best(m, INT_MAX);
        for (int i = 0; i < n; ++i) {
            int r = a[i] % m;
            if (a[i] < best[r]) best[r] = a[i];
        }

        vector<int> coinW;
        vector<int> coinR;

        // Residue 0 coins never improve a shortest distance.
        for (int r = 1; r < m; ++r) {
            if (best[r] != INT_MAX) {
                coinW.push_back(best[r]);
                coinR.push_back(r);
            }
        }

        const long long INF = (1LL << 62);
        vector<long long> dist(m, INF);

        priority_queue<
            pair<long long, int>,
            vector<pair<long long, int> >,
            greater<pair<long long, int> >
        > pq;

        dist[0] = 0;
        pq.push(make_pair(0LL, 0));

        while (!pq.empty()) {
            pair<long long, int> cur = pq.top();
            pq.pop();

            long long d = cur.first;
            int u = cur.second;

            if (d != dist[u]) continue;

            for (size_t i = 0; i < coinW.size(); ++i) {
                int v = u + coinR[i];
                if (v >= m) v -= m;

                long long nd = d + coinW[i];
                if (nd < dist[v]) {
                    dist[v] = nd;
                    pq.push(make_pair(nd, v));
                }
            }
        }

        long long answer = 0;
        for (int r = 0; r < m; ++r) {
            answer += dist[r] / m;
        }

        cout << answer << "\n";
    }

    return 0;
}
