#include <bits/stdc++.h>
using namespace std;

struct Flag {
    int o, a, b, k;
};

struct Edge {
    int to;
    long double w;
};

int n, s, t, N;
vector<Flag> flags;
vector<pair<int, long double>> fixedScore;
vector<vector<Edge>> g;

// Returns true if all "nobody eats" constraints can be satisfied.
bool feasible(long double T, long double eps) {
    for (int i = 0; i < N; ++i) g[i].clear();

    for (const Flag &f : flags) {
        if (f.o == 1) {
            // A must be at least (k - T) times B.
            long double lim = (long double)f.k - T;
            if (lim > 0.0L) {
                g[f.b].push_back({f.a, logl(lim)});
            }
        } else {
            // B must be less than (k + T) times A.
            g[f.b].push_back({f.a, -logl((long double)f.k + T)});
        }
    }

    for (const auto &p : fixedScore) {
        int v = p.first;
        long double w = p.second;
        g[0].push_back({v, w});
        g[v].push_back({0, -w});
    }

    vector<long double> dist(N, 0.0L);
    vector<int> len(N, 0);
    vector<char> inq(N, 1);
    deque<int> q;

    for (int i = 0; i < N; ++i) q.push_back(i);

    while (!q.empty()) {
        int u = q.front();
        q.pop_front();
        inq[u] = 0;

        for (const Edge &e : g[u]) {
            long double nd = dist[u] + e.w;
            if (dist[e.to] + eps < nd) {
                dist[e.to] = nd;
                len[e.to] = len[u] + 1;

                // A positive cycle means the constraints are impossible.
                if (len[e.to] >= N) return false;

                if (!inq[e.to]) {
                    inq[e.to] = 1;
                    q.push_back(e.to);
                }
            }
        }
    }

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> s >> t;

    flags.resize(s);
    for (int i = 0; i < s; ++i) {
        cin >> flags[i].o >> flags[i].a >> flags[i].b >> flags[i].k;
    }

    fixedScore.reserve(t);
    for (int i = 0; i < t; ++i) {
        int c, x;
        cin >> c >> x;
        fixedScore.push_back({c, logl((long double)x)});
    }

    N = n + 1;
    g.assign(N, {});

    // If nobody has to eat even for T = 0, there is no positive answer.
    if (feasible(0.0L, 1e-12L)) {
        cout << -1 << '\n';
        return 0;
    }

    long double lo = 0.0L, hi = 1e18L;

    for (int it = 0; it < 80; ++it) {
        long double mid = (lo + hi) * 0.5L;
        if (feasible(mid, 1e-15L)) {
            hi = mid;
        } else {
            lo = mid;
        }
    }

    cout << fixed << setprecision(10) << lo << '\n';
    return 0;
}
