#include <bits/stdc++.h>
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

static const int MAXN = 1005;

struct Point {
    int x, y, z;
};

static Point pts[MAXN];
static int dpLen[MAXN];
static vector<int> adj[MAXN];
static int pairU[MAXN], pairV[MAXN], distL[MAXN];
static int n;

static inline bool lessP(const Point &a, const Point &b) {
    return a.x < b.x && a.y < b.y && a.z < b.z;
}

static bool cmpP(const Point &a, const Point &b) {
    if (a.x != b.x) return a.x < b.x;
    if (a.y != b.y) return a.y < b.y;
    return a.z < b.z;
}

static bool bfsLayer() {
    queue<int> q;
    for (int u = 0; u < n; ++u) {
        if (pairU[u] == -1) {
            distL[u] = 0;
            q.push(u);
        } else {
            distL[u] = -1;
        }
    }
    bool reachFree = false;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (size_t k = 0; k < adj[u].size(); ++k) {
            int v = adj[u][k];
            int w = pairV[v];
            if (w == -1) {
                reachFree = true;
            } else if (distL[w] == -1) {
                distL[w] = distL[u] + 1;
                q.push(w);
            }
        }
    }
    return reachFree;
}

static bool dfsAug(int u) {
    for (size_t k = 0; k < adj[u].size(); ++k) {
        int v = adj[u][k];
        int w = pairV[v];
        if (w == -1 || (distL[w] == distL[u] + 1 && dfsAug(w))) {
            pairU[u] = v;
            pairV[v] = u;
            return true;
        }
    }
    distL[u] = -1;
    return false;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) {
        if (scanf("%d %d %d", &pts[i].x, &pts[i].y, &pts[i].z) != 3) return 0;
    }
    sort(pts, pts + n, cmpP);

    /* Question 1: longest strictly increasing (all three coordinates) chain. */
    int best = 0;
    for (int i = 0; i < n; ++i) {
        dpLen[i] = 1;
        for (int j = 0; j < i; ++j) {
            if (lessP(pts[j], pts[i]) && dpLen[j] + 1 > dpLen[i]) {
                dpLen[i] = dpLen[j] + 1;
            }
        }
        if (dpLen[i] > best) best = dpLen[i];
    }

    /* Question 2: minimum number of chains covering every point.
       Build the bipartite graph of the strict partial order; by the standard
       path-cover theorem the answer equals n - maximum matching. */
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (lessP(pts[i], pts[j])) adj[i].push_back(j);
        }
    }

    for (int i = 0; i < n; ++i) {
        pairU[i] = -1;
        pairV[i] = -1;
    }
    int match = 0;
    while (bfsLayer()) {
        for (int u = 0; u < n; ++u) {
            if (pairU[u] == -1 && dfsAug(u)) ++match;
        }
    }

    printf("%d\n%d\n", best, n - match);
    return 0;
}
