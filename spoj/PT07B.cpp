#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;

    if (N == 1) {
        cout << "1\n";
        return 0;
    }

    int M = 2 * (N - 1);
    vector<int> head(N + 1, -1);
    vector<int> to(M), nxt(M);
    int ec = 0;
    for (int i = 0; i < N - 1; ++i) {
        int u, v;
        cin >> u >> v;
        to[ec] = v; nxt[ec] = head[u]; head[u] = ec++;
        to[ec] = u; nxt[ec] = head[v]; head[v] = ec++;
    }

    vector<int> deg(N + 1, 0);
    for (int i = 1; i <= N; ++i) {
        int d = 0;
        for (int e = head[i]; e != -1; e = nxt[e]) ++d;
        deg[i] = d;
    }

    vector<int> w(N + 1);
    for (int i = 1; i <= N; ++i) w[i] = deg[i] - 1;

    vector<int> parent(N + 1, 0);
    vector<int> order;
    order.reserve(N);
    vector<int> stk;
    stk.push_back(1);
    parent[1] = -1;
    while (!stk.empty()) {
        int v = stk.back();
        stk.pop_back();
        order.push_back(v);
        for (int e = head[v]; e != -1; e = nxt[e]) {
            int u = to[e];
            if (u == parent[v]) continue;
            parent[u] = v;
            stk.push_back(u);
        }
    }

    vector<int> bestDown(N + 1, 0);
    vector<int> endDown(N + 1, 0);
    vector<int> bestChild1(N + 1, 0);
    vector<int> bestChild2(N + 1, 0);

    int bestSum = -1;
    int bestV = 1, bestC1 = 0, bestC2 = 0;

    for (int idx = N - 1; idx >= 0; --idx) {
        int v = order[idx];
        int b1 = 0, b2 = 0;
        int c1 = 0, c2 = 0;
        int e1 = v, e2 = v;

        for (int e = head[v]; e != -1; e = nxt[e]) {
            int u = to[e];
            if (u == parent[v]) continue;
            int val = bestDown[u];
            if (val > 0) {
                if (val > b1) {
                    b2 = b1; c2 = c1; e2 = e1;
                    b1 = val; c1 = u; e1 = endDown[u];
                } else if (val > b2) {
                    b2 = val; c2 = u; e2 = endDown[u];
                }
            }
        }

        bestDown[v] = w[v] + b1;
        if (c1 != 0) endDown[v] = e1;
        else endDown[v] = v;

        bestChild1[v] = c1;
        bestChild2[v] = c2;

        int cand = w[v] + b1 + b2;
        if (cand > bestSum) {
            bestSum = cand;
            bestV = v;
            bestC1 = c1;
            bestC2 = c2;
        }
    }

    vector<int> spine;
    if (bestC1 != 0) {
        int x = endDown[bestC1];
        while (x != bestV) {
            spine.push_back(x);
            x = parent[x];
        }
        spine.push_back(bestV);
    } else {
        spine.push_back(bestV);
    }

    if (bestC2 != 0) {
        vector<int> temp;
        int x = endDown[bestC2];
        while (x != bestV) {
            temp.push_back(x);
            x = parent[x];
        }
        reverse(temp.begin(), temp.end());
        for (int v : temp) spine.push_back(v);
    }

    vector<int> inSpine(N + 1, 0);
    for (int v : spine) inSpine[v] = 1;

    vector<pair<int,int>> edges;
    edges.reserve(N - 1);

    for (size_t i = 0; i + 1 < spine.size(); ++i) {
        edges.emplace_back(spine[i], spine[i+1]);
    }

    for (int v : spine) {
        for (int e = head[v]; e != -1; e = nxt[e]) {
            int u = to[e];
            if (!inSpine[u]) {
                edges.emplace_back(v, u);
            }
        }
    }

    for (auto &pr : edges) if (pr.first > pr.second) swap(pr.first, pr.second);
    sort(edges.begin(), edges.end());
    int K = (int)edges.size() + 1;
    cout << K << "\n";
    for (auto &pr : edges) {
        cout << pr.first << " " << pr.second << "\n";
    }

    return 0;
}
