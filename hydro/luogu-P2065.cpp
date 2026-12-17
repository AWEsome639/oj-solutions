#include <bits/stdc++.h>
using namespace std;

struct Dinic {
    struct Edge {
        int to, rev, cap;
    };

    int n;
    vector<vector<Edge>> g;
    vector<int> level, it;

    Dinic(int n) : n(n), g(n), level(n), it(n) {}

    void addEdge(int v, int u, int cap) {
        Edge a{u, (int)g[u].size(), cap};
        Edge b{v, (int)g[v].size(), 0};
        g[v].push_back(a);
        g[u].push_back(b);
    }

    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);

        while (!q.empty()) {
            int v = q.front();
            q.pop();

            for (const Edge &e : g[v]) {
                if (e.cap > 0 && level[e.to] == -1) {
                    level[e.to] = level[v] + 1;
                    q.push(e.to);
                }
            }
        }

        return level[t] != -1;
    }

    int dfs(int v, int t, int f) {
        if (v == t) return f;

        for (int &i = it[v]; i < (int)g[v].size(); ++i) {
            Edge &e = g[v][i];

            if (e.cap > 0 && level[e.to] == level[v] + 1) {
                int pushed = dfs(e.to, t, min(f, e.cap));

                if (pushed > 0) {
                    e.cap -= pushed;
                    g[e.to][e.rev].cap += pushed;
                    return pushed;
                }
            }
        }

        return 0;
    }

    int maxFlow(int s, int t) {
        int flow = 0;

        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);

            while (true) {
                int pushed = dfs(s, t, INT_MAX);
                if (pushed == 0) break;
                flow += pushed;
            }
        }

        return flow;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int LIMIT = 4000;
    vector<bool> composite(LIMIT + 1, false);
    vector<int> smallPrimes;

    for (int i = 2; i <= LIMIT; ++i) {
        if (!composite[i]) {
            smallPrimes.push_back(i);

            if (1LL * i * i <= LIMIT) {
                for (int j = i * i; j <= LIMIT; j += i) {
                    composite[j] = true;
                }
            }
        }
    }

    int T;
    cin >> T;

    while (T--) {
        int m, n;
        cin >> m >> n;

        vector<int> blue(m), red(n);

        for (int i = 0; i < m; ++i) cin >> blue[i];
        for (int i = 0; i < n; ++i) cin >> red[i];

        unordered_map<int, int> primeId;
        vector<int> primeList;
        vector<vector<int>> blueFactors(m), redFactors(n);

        auto factorize = [&](int x) {
            vector<int> res;
            int y = x;

            for (int p : smallPrimes) {
                if (1LL * p * p > y) break;

                if (y % p == 0) {
                    res.push_back(p);

                    while (y % p == 0) {
                        y /= p;
                    }
                }
            }

            if (y > 1) res.push_back(y);
            return res;
        };

        auto getPrimeId = [&](int p) {
            auto it = primeId.find(p);
            if (it != primeId.end()) return it->second;

            int id = (int)primeList.size();
            primeId[p] = id;
            primeList.push_back(p);
            return id;
        };

        for (int i = 0; i < m; ++i) {
            vector<int> factors = factorize(blue[i]);

            for (int p : factors) {
                blueFactors[i].push_back(getPrimeId(p));
            }
        }

        for (int i = 0; i < n; ++i) {
            vector<int> factors = factorize(red[i]);

            for (int p : factors) {
                redFactors[i].push_back(getPrimeId(p));
            }
        }

        int primeCount = (int)primeList.size();

        int source = 0;
        int blueBase = 1;
        int primeBase = blueBase + m;
        int redBase = primeBase + primeCount;
        int sink = redBase + n;

        Dinic dinic(sink + 1);

        for (int i = 0; i < m; ++i) {
            dinic.addEdge(source, blueBase + i, 1);

            for (int id : blueFactors[i]) {
                dinic.addEdge(blueBase + i, primeBase + id, 1);
            }
        }

        for (int i = 0; i < n; ++i) {
            dinic.addEdge(redBase + i, sink, 1);

            for (int id : redFactors[i]) {
                dinic.addEdge(primeBase + id, redBase + i, 1);
            }
        }

        cout << dinic.maxFlow(source, sink) << '\n';
    }

    return 0;
}
