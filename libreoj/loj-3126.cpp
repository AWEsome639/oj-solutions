#include <bits/stdc++.h>
using namespace std;
// COCI 2018/2019 #1 Teoreticar: proper edge coloring of bipartite graph with X = smallest power of two >= max degree
int L, R, M;
vector<int> U, V, deg, head, ptr, col;
vector<int> to, nxt;
vector<char> used;
vector<int> stV, stE, circuit;
int maxEdgeAlloc;
void solve(vector<int> ids, int k, int base) {
    if (ids.empty()) return;
    if (k == 0) {
        for (int e : ids) col[e] = base;
        return;
    }
    int mcur = (int)ids.size();
    vector<int> touched; touched.reserve(2 * mcur);
    for (int e : ids) {
        int u = U[e], v = V[e];
        if (deg[u] == 0) touched.push_back(u);
        if (deg[v] == 0) touched.push_back(v);
        deg[u]++; deg[v]++;
    }
    vector<int> oddL, oddR;
    for (int v : touched) {
        if (deg[v] & 1) {
            if (v <= L) oddL.push_back(v); else oddR.push_back(v);
        }
    }
    for (int v : touched) { deg[v] = 0; head[v] = -1; }
    int ecur = 0;
    auto addEuler = [&](int u, int v) {
        int e = ecur++;
        to[2*e] = v; nxt[2*e] = head[u]; head[u] = 2*e;
        to[2*e+1] = u; nxt[2*e+1] = head[v]; head[v] = 2*e+1;
    };
    for (int e : ids) addEuler(U[e], V[e]);
    int dcur = L + R;
    int remL = -1, remR = -1;
    for (size_t i = 0; i + 1 < oddL.size(); i += 2) {
        int d = ++dcur; head[d] = -1;
        addEuler(oddL[i], d); addEuler(oddL[i+1], d);
    }
    if (oddL.size() & 1) remL = oddL.back();
    for (size_t i = 0; i + 1 < oddR.size(); i += 2) {
        int d = ++dcur; head[d] = -1;
        addEuler(d, oddR[i]); addEuler(d, oddR[i+1]);
    }
    if (oddR.size() & 1) remR = oddR.back();
    if (remL != -1 && remR != -1) addEuler(remL, remR);
    for (int v : touched) ptr[v] = head[v];
    for (int v = L + R + 1; v <= dcur; v++) ptr[v] = head[v];
    fill(used.begin(), used.begin() + ecur, 0);
    vector<int> v0, v1;
    v0.reserve(mcur / 2 + 1); v1.reserve(mcur / 2 + 1);
    for (int s : touched) {
        if (head[s] == -1) continue;
        int &ps = ptr[s];
        while (ps != -1 && used[ps >> 1]) ps = nxt[ps];
        if (ps == -1) continue;
        stV.clear(); stE.clear(); circuit.clear();
        stV.push_back(s);
        while (!stV.empty()) {
            int u = stV.back();
            int &p = ptr[u];
            while (p != -1 && used[p >> 1]) p = nxt[p];
            if (p != -1) {
                int arc = p;
                int e = arc >> 1;
                used[e] = 1;
                p = nxt[arc];
                stE.push_back(e);
                stV.push_back(to[arc]);
            } else {
                stV.pop_back();
                if (!stE.empty()) { circuit.push_back(stE.back()); stE.pop_back(); }
            }
        }
        reverse(circuit.begin(), circuit.end());
        int par = 0;
        for (int e: circuit) {
            if (e < mcur) {
                int orig = ids[e];
                if (par) v1.push_back(orig); else v0.push_back(orig);
            }
            par ^= 1;
        }
    }
    vector<int>().swap(ids);
    int half = 1 << (k - 1);
    solve(std::move(v0), k - 1, base);
    solve(std::move(v1), k - 1, base + half);
}
int main() {
    if (scanf("%d %d %d", &L, &R, &M) != 3) return 0;
    U.resize(M); V.resize(M);
    int maxV = L + R + (L + R) / 2 + 10;
    deg.assign(maxV, 0); head.assign(maxV, -1); ptr.assign(maxV, -1); col.assign(M, 0);
    vector<int> d(L + R + 2, 0);
    for (int i = 0; i < M; i++) {
        int a, b; scanf("%d %d", &a, &b);
        U[i] = a; V[i] = L + b;
        d[a]++; d[L + b]++;
    }
    int Delta = 0;
    for (int v = 1; v <= L + R; v++) Delta = max(Delta, d[v]);
    int k = 0; while ((1 << k) < Delta) k++;
    maxEdgeAlloc = M + L + R + 10;
    to.resize(2 * maxEdgeAlloc); nxt.resize(2 * maxEdgeAlloc);
    used.resize(maxEdgeAlloc);
    vector<int> ids(M); iota(ids.begin(), ids.end(), 0);
    solve(std::move(ids), k, 0);
    int K = 1 << k;
    printf("%d\n", K);
    for (int i = 0; i < M; i++) printf("%d\n", col[i] + 1);
    return 0;
}
