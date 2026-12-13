#include <bits/stdc++.h>
using namespace std;

struct Ent { int to, slot, rev; };

int main() {
    int n, m;
    long long mod;
    scanf("%d %d %lld", &n, &m, &mod);
    vector<vector<int>> A(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int x, y; scanf("%d %d", &x, &y);
        A[x].push_back(y); A[y].push_back(x);
    }
    vector<vector<Ent>> B(m + 1);
    for (int e = 0; e < m - 1; e++) {
        int x, y; scanf("%d %d", &x, &y);
        B[x].push_back({y, 2 * e, 2 * e + 1});
        B[y].push_back({x, 2 * e + 1, 2 * e});
    }

    vector<int> par(n + 1, 0);
    vector<vector<int>> ch(n + 1);
    vector<int> order;
    vector<int> stk;
    stk.push_back(1);
    par[1] = -1;
    while (!stk.empty()) {
        int u = stk.back(); stk.pop_back();
        order.push_back(u);
        for (int v : A[u]) {
            if (v != par[u]) {
                par[v] = u;
                ch[u].push_back(v);
                stk.push_back(v);
            }
        }
    }

    int slots = 2 * (m - 1);
    vector<vector<int>> E(n + 1);
    vector<long long> rootG(m + 1, 0);

    for (int idx = (int)order.size() - 1; idx >= 0; idx--) {
        int a = order[idx];
        const vector<int>& c = ch[a];
        int d = (int)c.size();
        vector<int> ea(slots, 0);

        for (int u = 1; u <= m; u++) {
            const vector<Ent>& ent = B[u];
            int deg = (int)ent.size();
            long long gun = 0;
            if (d == 0) {
                gun = 1 % mod;
            } else if (d == 1) {
                for (const Ent& e : ent) gun += E[c[0]][e.rev];
            } else if (d == 2) {
                for (int i = 0; i < deg; i++)
                    for (int j = 0; j < deg; j++) {
                        if (i == j) continue;
                        gun += (long long)E[c[0]][ent[i].rev] * E[c[1]][ent[j].rev];
                    }
            } else {
                for (int i = 0; i < deg; i++)
                    for (int j = 0; j < deg; j++) {
                        if (j == i) continue;
                        for (int l = 0; l < deg; l++) {
                            if (l == i || l == j) continue;
                            long long term = (long long)E[c[0]][ent[i].rev] * E[c[1]][ent[j].rev] % mod;
                            term = term * E[c[2]][ent[l].rev] % mod;
                            gun += term;
                        }
                    }
            }
            gun %= mod;

            if (d == 0) {
                for (const Ent& e : ent) ea[e.slot] = (int)(1 % mod);
            } else {
                for (int pi = 0; pi < deg; pi++) {
                    long long val = 0;
                    if (d == 1) {
                        for (int i = 0; i < deg; i++) {
                            if (i == pi) continue;
                            val += E[c[0]][ent[i].rev];
                        }
                    } else if (d == 2) {
                        for (int i = 0; i < deg; i++) {
                            if (i == pi) continue;
                            for (int j = 0; j < deg; j++) {
                                if (j == pi || j == i) continue;
                                val += (long long)E[c[0]][ent[i].rev] * E[c[1]][ent[j].rev];
                            }
                        }
                    } else {
                        for (int i = 0; i < deg; i++) {
                            if (i == pi) continue;
                            for (int j = 0; j < deg; j++) {
                                if (j == pi || j == i) continue;
                                for (int l = 0; l < deg; l++) {
                                    if (l == pi || l == i || l == j) continue;
                                    long long term = (long long)E[c[0]][ent[i].rev] * E[c[1]][ent[j].rev] % mod;
                                    term = term * E[c[2]][ent[l].rev] % mod;
                                    val += term;
                                }
                            }
                        }
                    }
                    ea[ent[pi].slot] = (int)(val % mod);
                }
            }
            if (a == 1) rootG[u] = gun;
        }
        E[a] = move(ea);
        for (int x : c) E[x].clear();
    }

    long long ans = 0;
    for (int u = 1; u <= m; u++) ans += rootG[u];
    printf("%lld\n", ans % mod);
    return 0;
}
// Time: O(n * m * d^2), d <= 3, Memory: O(n * m)
