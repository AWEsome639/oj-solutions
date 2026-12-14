#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<vector<int>> adj;
vector<vector<int>> eid;
vector<vector<int>> ecol;
vector<int> matchR, matchL, vis;

bool dfs(int u) {
    for (int k = 0; k < (int)adj[u].size(); k++) {
        int v = adj[u][k];
        if (vis[v]) continue;
        vis[v] = 1;
        if (matchR[v] == 0 || dfs(matchR[v])) {
            matchR[v] = u;
            matchL[u] = v;
            return true;
        }
    }
    return false;
}

vector<vector<int>> radj, rcol, rid;
vector<int> rpar, rpe, rpref, rvis;
int foundU, foundV, foundE;

bool rdfs(int u) {
    rvis[u] = 1;
    for (int k = 0; k < (int)radj[u].size(); k++) {
        int v = radj[u][k];
        int c = rcol[u][k];
        int id = rid[u][k];
        if (!rvis[v]) {
            rpar[v] = u;
            rpe[v] = id;
            rpref[v] = rpref[u] ^ c;
            if (rdfs(v)) return true;
        } else if (rvis[v] == 1) {
            if ((rpref[u] ^ rpref[v] ^ c) == 1) {
                foundU = u; foundV = v; foundE = id;
                return true;
            }
        }
    }
    rvis[u] = 2;
    return false;
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        scanf("%d %d", &n, &m);
        adj.assign(n + 1, {});
        eid.assign(n + 1, {});
        ecol.assign(n + 1, {});
        vector<int> U(m + 1), V(m + 1), C(m + 1);
        for (int i = 1; i <= m; i++) {
            int u, v, c;
            scanf("%d %d %d", &u, &v, &c);
            U[i] = u; V[i] = v; C[i] = c;
            adj[u].push_back(v);
            eid[u].push_back(i);
            ecol[u].push_back(c);
        }
        matchR.assign(2 * n + 1, 0);
        matchL.assign(n + 1, 0);
        int matched = 0;
        for (int u = 1; u <= n; u++) {
            vis.assign(2 * n + 1, 0);
            if (dfs(u)) matched++;
        }
        if (matched < n) {
            printf("-1\n");
            continue;
        }
        int black = 0;
        for (int l = 1; l <= n; l++) {
            int r = matchL[l];
            for (int k = 0; k < (int)adj[l].size(); k++) {
                if (adj[l][k] == r && ecol[l][k] == 1) { black++; break; }
            }
        }

        if (black % 2 == 1) {
            radj.assign(2 * n + 1, {});
            rcol.assign(2 * n + 1, {});
            rid.assign(2 * n + 1, {});
            for (int l = 1; l <= n; l++) {
                for (int k = 0; k < (int)adj[l].size(); k++) {
                    int r = adj[l][k];
                    int id = eid[l][k];
                    int c = ecol[l][k];
                    if (matchL[l] == r) {
                        radj[r].push_back(l);
                        rcol[r].push_back(c);
                        rid[r].push_back(id);
                    } else {
                        radj[l].push_back(r);
                        rcol[l].push_back(c);
                        rid[l].push_back(id);
                    }
                }
            }
            rpar.assign(2 * n + 1, 0);
            rpe.assign(2 * n + 1, 0);
            rpref.assign(2 * n + 1, 0);
            rvis.assign(2 * n + 1, 0);
            foundU = foundV = foundE = 0;
            for (int s = 1; s <= 2 * n && !foundU; s++) {
                if (!rvis[s]) rdfs(s);
            }
            if (!foundU) {
                printf("-1\n");
                continue;
            }
            set<int> flipped;
            int cur = foundU;
            while (cur != foundV) {
                flipped.insert(rpe[cur]);
                cur = rpar[cur];
            }
            flipped.insert(foundE);
            vector<int> newMatchL(n + 1, 0), newMatchR(2 * n + 1, 0);
            for (int l = 1; l <= n; l++) {
                for (int k = 0; k < (int)adj[l].size(); k++) {
                    int r = adj[l][k];
                    int id = eid[l][k];
                    bool wasMatched = (matchL[l] == r);
                    bool inCycle = flipped.count(id) > 0;
                    bool nowMatched = inCycle ? !wasMatched : wasMatched;
                    if (nowMatched) { newMatchL[l] = r; newMatchR[r] = l; }
                }
            }
            matchL = newMatchL;
            matchR = newMatchR;
            black = 0;
            for (int l = 1; l <= n; l++) {
                int r = matchL[l];
                for (int k = 0; k < (int)adj[l].size(); k++) {
                    if (adj[l][k] == r && ecol[l][k] == 1) { black++; break; }
                }
            }
            if (black % 2 == 1) {
                printf("-1\n");
                continue;
            }
        }

        for (int l = 1; l <= n; l++) {
            int r = matchL[l];
            for (int k = 0; k < (int)adj[l].size(); k++) {
                if (adj[l][k] == r) {
                    printf("%d%c", eid[l][k], l == n ? '\n' : ' ');
                    break;
                }
            }
        }
    }
    return 0;
}
// Time: O(T * n * m), Memory: O(n + m)
