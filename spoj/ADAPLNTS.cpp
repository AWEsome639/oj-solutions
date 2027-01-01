#include <bits/stdc++.h>
using namespace std;

static int N, M;
static vector<vector<int> > adj;
static vector<int> matchL, matchR, distv;

static bool bfsHop() {
    deque<int> q;
    for (int u = 0; u < N; ++u) {
        if (matchL[u] < 0) { distv[u] = 0; q.push_back(u); }
        else distv[u] = -1;
    }
    bool found = false;
    while (!q.empty()) {
        int u = q.front(); q.pop_front();
        int du = distv[u];
        for (size_t k = 0; k < adj[u].size(); ++k) {
            int v = adj[u][k];
            int w = matchR[v];
            if (w < 0) found = true;
            else if (distv[w] < 0) { distv[w] = du + 1; q.push_back(w); }
        }
    }
    return found;
}

static bool dfsHop(int u) {
    int du = distv[u];
    for (size_t k = 0; k < adj[u].size(); ++k) {
        int v = adj[u][k];
        int w = matchR[v];
        if (w < 0 || (distv[w] == du + 1 && dfsHop(w))) {
            matchL[u] = v; matchR[v] = u;
            return true;
        }
    }
    distv[u] = -1;
    return false;
}

static int igcd(int a, int b) {
    while (b) { int t = a % b; a = b; b = t; }
    return a;
}

int main() {
    static char buf[1 << 26];
    size_t len = fread(buf, 1, sizeof(buf), stdin);
    const char *p = buf, *e = buf + len;
    vector<int> A, B;
    while (true) {
        /* skip non-digits */
        while (p < e && (*p < '0' || *p > '9') && *p != '-') ++p;
        if (p >= e) break;
        int sign = 1;
        if (*p == '-') { sign = -1; ++p; }
        int val = 0;
        while (p < e && *p >= '0' && *p <= '9') { val = val * 10 + (*p - '0'); ++p; }
        /* first token of a test case */
        N = sign * val;
        /* read M */
        while (p < e && (*p < '0' || *p > '9')) ++p;
        M = 0;
        while (p < e && *p >= '0' && *p <= '9') { M = M * 10 + (*p - '0'); ++p; }
        if (N < 1) N = 1;
        if (M < 1) M = 1;
        A.assign(N, 1);
        B.assign(M, 1);
        for (int i = 0; i < N; ++i) {
            while (p < e && (*p < '0' || *p > '9')) ++p;
            int v = 0;
            while (p < e && *p >= '0' && *p <= '9') { v = v * 10 + (*p - '0'); ++p; }
            A[i] = v;
        }
        for (int i = 0; i < M; ++i) {
            while (p < e && (*p < '0' || *p > '9')) ++p;
            int v = 0;
            while (p < e && *p >= '0' && *p <= '9') { v = v * 10 + (*p - '0'); ++p; }
            B[i] = v;
        }
        adj.assign(N, vector<int>());
        for (int i = 0; i < N; ++i) {
            if (A[i] == 1) continue;
            for (int j = 0; j < M; ++j) {
                if (B[j] == 1) continue;
                if (igcd(A[i], B[j]) > 1) adj[i].push_back(j);
            }
        }
        matchL.assign(N, -1);
        matchR.assign(M, -1);
        distv.assign(N, 0);
        int matching = 0;
        while (bfsHop()) {
            for (int u = 0; u < N; ++u) {
                if (matchL[u] < 0 && dfsHop(u)) ++matching;
            }
        }
        printf("%d\n", N + M - matching);
    }
    return 0;
}
