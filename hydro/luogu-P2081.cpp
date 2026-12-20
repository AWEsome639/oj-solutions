#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to;
    int w;
    int id;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<vector<Edge>> adj(n);
    vector<int> deg(n, 0);

    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        --u;
        --v;
        adj[u].push_back({v, w, i});
        adj[v].push_back({u, w, i});
        ++deg[u];
        ++deg[v];
    }

    cout.setf(ios::fixed);
    cout << setprecision(5);

    if (n == 1) {
        cout << 0.0 << '\n';
        return 0;
    }

    double answer = 0.0;

    if (m == n) {
        // The graph is unicyclic. Find the cycle by removing leaves.
        vector<char> inCycle(n, 1);
        vector<int> workDeg = deg;
        queue<int> que;

        for (int i = 0; i < n; ++i) {
            if (workDeg[i] == 1) que.push(i);
        }

        while (!que.empty()) {
            int u = que.front();
            que.pop();

            if (!inCycle[u]) continue;
            inCycle[u] = 0;

            for (const Edge &e : adj[u]) {
                int v = e.to;
                if (inCycle[v]) {
                    --workDeg[v];
                    if (workDeg[v] == 1) que.push(v);
                }
            }
        }

        int start = -1;
        for (int i = 0; i < n; ++i) {
            if (inCycle[i]) {
                start = i;
                break;
            }
        }

        // Put cycle vertices into cyclic order.
        vector<int> order;
        vector<int> cycleW;

        int prev = -1;
        int cur = start;

        while (true) {
            order.push_back(cur);

            int nxt = -1;
            int wnext = 0;

            for (const Edge &e : adj[cur]) {
                if (inCycle[e.to] && e.to != prev) {
                    nxt = e.to;
                    wnext = e.w;
                    break;
                }
            }

            cycleW.push_back(wnext);

            if (nxt == start) break;
            prev = cur;
            cur = nxt;
        }

        int K = (int)order.size();

        // Root every attached tree at its cycle vertex.
        vector<int> parent(n, -2);
        vector<int> parentW(n, 0);
        queue<int> bfsQue;

        for (int c : order) {
            parent[c] = -1;
            bfsQue.push(c);
        }

        vector<int> bfsOrder;

        while (!bfsQue.empty()) {
            int u = bfsQue.front();
            bfsQue.pop();

            for (const Edge &e : adj[u]) {
                int v = e.to;

                if (inCycle[v]) continue;

                if (parent[v] == -2) {
                    parent[v] = u;
                    parentW[v] = e.w;
                    bfsQue.push(v);
                    bfsOrder.push_back(v);
                }
            }
        }

        // up[v] is the probability that the path traverses v -> parent[v].
        vector<double> childSum(n, 0.0);
        vector<double> up(n, 0.0);

        for (int i = (int)bfsOrder.size() - 1; i >= 0; --i) {
            int v = bfsOrder[i];

            if (deg[v] == 1) {
                up[v] = 1.0 / n;
            } else {
                up[v] = 1.0 / (1.0 * n * deg[v])
                      + childSum[v] / (deg[v] - 1);
            }

            if (parent[v] != -1) {
                childSum[parent[v]] += up[v];
            }
        }

        // q[v] is the probability of entering the cycle at v
        // and then choosing one fixed direction.
        vector<double> qval(n, 0.0);
        vector<double> cval(n, 0.0);

        for (int c : order) {
            qval[c] = 1.0 / (1.0 * n * deg[c])
                    + childSum[c] / (deg[c] - 1);
            cval[c] = 1.0 / (deg[c] - 1);
        }

        auto calcDirection = [&](const vector<int> &ord,
                                 vector<double> &F,
                                 vector<double> &lastProb) {
            int sz = (int)ord.size();

            F.assign(sz, 0.0);
            lastProb.assign(sz, 0.0);

            double prod = 1.0;
            double wrapSum = 0.0;

            for (int a = sz - 1; a >= 2; --a) {
                wrapSum += qval[ord[a]] * prod;
                prod *= cval[ord[a]];
            }

            F[0] = qval[ord[0]] + cval[ord[0]] * wrapSum;

            double total = 1.0;
            for (int x : ord) total *= cval[x];

            for (int i = 0; i < sz; ++i) {
                int j = (i + 1) % sz;
                double den = cval[ord[i]] * cval[ord[j]];

                if (total > 0.0 && den > 0.0) {
                    lastProb[i] = qval[ord[j]] * (total / den);
                } else {
                    lastProb[i] = 0.0;
                }
            }

            for (int i = 1; i < sz; ++i) {
                F[i] = qval[ord[i]]
                     + cval[ord[i]] * (F[i - 1] - lastProb[i]);
            }
        };

        vector<double> Fplus, Lplus, Fminus, Lminus;

        calcDirection(order, Fplus, Lplus);

        vector<int> rev(K);
        rev[0] = order[0];

        for (int j = 1; j < K; ++j) {
            rev[j] = order[K - j];
        }

        calcDirection(rev, Fminus, Lminus);

        vector<double> inPlus(n, 0.0), inMinus(n, 0.0);
        vector<double> lastPlus(n, 0.0), lastMinus(n, 0.0);

        for (int i = 0; i < K; ++i) {
            inPlus[order[(i + 1) % K]] += Fplus[i];
            lastPlus[order[i]] = Lplus[i];

            inMinus[rev[(i + 1) % K]] += Fminus[i];
            lastMinus[rev[i]] = Lminus[i];
        }

        // down[v] is the probability that the path traverses parent[v] -> v.
        vector<double> down(n, 0.0);

        for (int c : order) {
            for (const Edge &e : adj[c]) {
                int v = e.to;

                if (inCycle[v]) continue;
                if (parent[v] != c) continue;

                double val = 1.0 / (1.0 * n * deg[c]);
                val += (childSum[c] - up[v]) / (deg[c] - 1);

                val += (inPlus[c] - lastPlus[c]) / (deg[c] - 1);
                if (deg[c] > 2) {
                    val += lastPlus[c] / (deg[c] - 2);
                }

                val += (inMinus[c] - lastMinus[c]) / (deg[c] - 1);
                if (deg[c] > 2) {
                    val += lastMinus[c] / (deg[c] - 2);
                }

                down[v] = val;
            }
        }

        for (int u : bfsOrder) {
            for (const Edge &e : adj[u]) {
                int v = e.to;

                if (parent[v] != u) continue;

                double others = down[u] + childSum[u] - up[v];
                down[v] = 1.0 / (1.0 * n * deg[u])
                        + others / (deg[u] - 1);
            }
        }

        for (int v = 0; v < n; ++v) {
            if (!inCycle[v]) {
                answer += 1.0 * parentW[v] * (up[v] + down[v]);
            }
        }

        for (int i = 0; i < K; ++i) {
            answer += 1.0 * cycleW[i] * Fplus[i];
        }

        for (int i = 0; i < K; ++i) {
            int u = rev[i];
            int v = rev[(i + 1) % K];

            int w = 0;
            for (const Edge &e : adj[u]) {
                if (e.to == v) {
                    w = e.w;
                    break;
                }
            }

            answer += 1.0 * w * Fminus[i];
        }
    } else {
        // The graph is a tree.
        int root = 0;

        vector<int> parent(n, -2);
        vector<int> parentW(n, 0);
        parent[root] = -1;

        queue<int> que;
        que.push(root);

        vector<int> bfsOrder;

        while (!que.empty()) {
            int u = que.front();
            que.pop();

            for (const Edge &e : adj[u]) {
                int v = e.to;

                if (parent[v] == -2) {
                    parent[v] = u;
                    parentW[v] = e.w;
                    que.push(v);
                    bfsOrder.push_back(v);
                }
            }
        }

        vector<double> childSum(n, 0.0);
        vector<double> up(n, 0.0);

        for (int i = (int)bfsOrder.size() - 1; i >= 0; --i) {
            int v = bfsOrder[i];

            if (deg[v] == 1) {
                up[v] = 1.0 / n;
            } else {
                up[v] = 1.0 / (1.0 * n * deg[v])
                      + childSum[v] / (deg[v] - 1);
            }

            childSum[parent[v]] += up[v];
        }

        vector<double> down(n, 0.0);

        for (int v : bfsOrder) {
            int u = parent[v];

            double others;
            if (u == root) {
                others = childSum[u] - up[v];
            } else {
                others = down[u] + childSum[u] - up[v];
            }

            if (deg[u] == 1) {
                down[v] = 1.0 / n;
            } else {
                down[v] = 1.0 / (1.0 * n * deg[u])
                        + others / (deg[u] - 1);
            }
        }

        for (int v : bfsOrder) {
            answer += 1.0 * parentW[v] * (up[v] + down[v]);
        }
    }

    cout << answer << '\n';
    return 0;
}
