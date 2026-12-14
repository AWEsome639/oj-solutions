#include <bits/stdc++.h>
using namespace std;

typedef double ld;
const ld PI = acos(-1.0);
const ld EPS = 1e-9;

int n;
ld R;
vector<ld> rho, phi, L, H;
vector<bool> full;

struct HK {
    int n;
    vector<vector<int>> adj;
    vector<int> pairU, pairV, dist;
    HK(int n) : n(n), adj(n), pairU(n, -1), pairV(n, -1), dist(n) {}
    void clear() {
        for (auto &v : adj) v.clear();
        fill(pairU.begin(), pairU.end(), -1);
        fill(pairV.begin(), pairV.end(), -1);
    }
    bool bfs() {
        queue<int> q;
        for (int u = 0; u < n; u++) {
            if (pairU[u] == -1) { dist[u] = 0; q.push(u); }
            else dist[u] = INT_MAX;
        }
        bool found = false;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                if (pairV[v] == -1) found = true;
                else if (dist[pairV[v]] == INT_MAX) {
                    dist[pairV[v]] = dist[u] + 1;
                    q.push(pairV[v]);
                }
            }
        }
        return found;
    }
    bool dfs(int u) {
        for (int v : adj[u]) {
            if (pairV[v] == -1 || (dist[pairV[v]] == dist[u] + 1 && dfs(pairV[v]))) {
                pairU[u] = v; pairV[v] = u; return true;
            }
        }
        dist[u] = INT_MAX;
        return false;
    }
    bool match() {
        int cnt = 0;
        while (bfs()) {
            for (int u = 0; u < n; u++)
                if (pairU[u] == -1 && dfs(u)) cnt++;
        }
        return cnt == n;
    }
};

ld norm(ld a) {
    a = fmod(a, 2 * PI);
    if (a < 0) a += 2 * PI;
    return a;
}

bool inInterval(ld theta, ld l, ld r) {
    if (l <= r + EPS) return theta >= l - EPS && theta <= r + EPS;
    return theta >= l - EPS || theta <= r + EPS;
}

bool feasible(ld T) {
    vector<ld> cand;
    for (int i = 0; i < n; i++) {
        if (rho[i] < EPS) {
            if (R <= T + EPS) { full[i] = true; L[i] = 0; H[i] = 2 * PI; }
            else return false;
            continue;
        }
        ld c = (rho[i] * rho[i] + R * R - T * T) / (2 * rho[i] * R);
        if (c >= 1 - EPS) return false;
        if (c <= -1 + EPS) { full[i] = true; L[i] = 0; H[i] = 2 * PI; continue; }
        full[i] = false;
        ld alpha = acos(c);
        L[i] = norm(phi[i] - alpha);
        H[i] = norm(phi[i] + alpha);
        cand.push_back(L[i]);
        cand.push_back(H[i]);
    }
    HK hk(n);
    for (ld delta : cand) {
        hk.clear();
        bool ok = true;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                ld theta = norm(delta + 2 * PI * j / n);
                if (full[i] || inInterval(theta, L[i], H[i])) hk.adj[i].push_back(j);
            }
            if (hk.adj[i].empty()) { ok = false; break; }
        }
        if (ok && hk.match()) return true;
    }
    return false;
}

int main() {
    scanf("%d %lf", &n, &R);
    rho.resize(n); phi.resize(n); L.resize(n); H.resize(n); full.resize(n);
    ld maxRho = 0;
    for (int i = 0; i < n; i++) {
        double x, y;
        scanf("%lf %lf", &x, &y);
        rho[i] = hypot(x, y);
        phi[i] = atan2(y, x);
        maxRho = max(maxRho, rho[i]);
    }
    ld lo = 0, hi = R + maxRho;
    for (int it = 0; it < 50; it++) {
        ld mid = (lo + hi) / 2;
        if (feasible(mid)) hi = mid;
        else lo = mid;
    }
    printf("%.8f\n", hi);
    return 0;
}
// Time: O(50 * n^2 * n sqrt n), Memory: O(n^2)
