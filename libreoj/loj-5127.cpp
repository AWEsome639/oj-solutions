#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<int> A, B, EU, EV;
vector<int> dsuPar, dsuSz, markCnt;
vector<pair<int, int> > hist;
vector<vector<int> > seg;
vector<vector<int> > byA, byB;
int baseS;
bool okGlobal;

int findRoot(int x) {
    while (dsuPar[x] != x) x = dsuPar[x];
    return x;
}
void unite(int a, int b) {
    a = findRoot(a); b = findRoot(b);
    if (a == b) return;
    if (dsuSz[a] < dsuSz[b]) swap(a, b);
    dsuPar[b] = a; dsuSz[a] += dsuSz[b];
    hist.push_back(make_pair(b, a));
}
void rollback(size_t snap) {
    while (hist.size() > snap) {
        pair<int, int> c = hist.back(); hist.pop_back();
        dsuPar[c.first] = c.first;
        dsuSz[c.second] -= dsuSz[c.first];
    }
}

bool solveNode(int idx, int S) {
    size_t snap = hist.size();
    for (size_t i = 0; i < seg[idx].size(); i++) {
        int e = seg[idx][i];
        unite(EU[e], EV[e]);
    }
    bool res = true;
    if (idx >= S) {
        int color = idx - S + 1;
        if (color <= n) {
            for (size_t i = 0; i < byA[color].size(); i++) {
                int v = byA[color][i];
                markCnt[findRoot(v)]++;
            }
            for (size_t i = 0; i < byB[color].size(); i++) {
                int v = byB[color][i];
                if (markCnt[findRoot(v)] == 0) { res = false; break; }
            }
            for (size_t i = 0; i < byA[color].size(); i++) {
                int v = byA[color][i];
                markCnt[findRoot(v)]--;
            }
        }
    } else {
        if (!solveNode(idx << 1, S)) res = false;
        if (res && !solveNode(idx << 1 | 1, S)) res = false;
    }
    rollback(snap);
    return res;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        scanf("%d%d", &n, &m);
        A.resize(n + 1); B.resize(n + 1);
        for (int i = 1; i <= n; i++) scanf("%d", &A[i]);
        for (int i = 1; i <= n; i++) scanf("%d", &B[i]);
        EU.resize(m); EV.resize(m);
        bool possible = true;
        for (int i = 0; i < m; i++) {
            scanf("%d%d", &EU[i], &EV[i]);
        }
        for (int i = 1; i <= n; i++) if (A[i] < B[i]) possible = false;
        if (!possible) { out += "0\n"; continue; }
        baseS = 1;
        while (baseS < n) baseS <<= 1;
        seg.assign(2 * baseS, vector<int>());
        for (int i = 0; i < m; i++) {
            int u = EU[i], v = EV[i];
            int L = max(B[u], B[v]);
            int R = min(A[u], A[v]);
            if (L > R) continue;
            if (L < 1) L = 1;
            if (R > n) R = n;
            int l = L - 1 + baseS, r = R - 1 + baseS;
            while (l <= r) {
                if (l & 1) seg[l++].push_back(i);
                if (!(r & 1)) seg[r--].push_back(i);
                l >>= 1; r >>= 1;
            }
        }
        byA.assign(n + 1, vector<int>());
        byB.assign(n + 1, vector<int>());
        for (int i = 1; i <= n; i++) {
            if (A[i] >= 1 && A[i] <= n) byA[A[i]].push_back(i);
            if (B[i] >= 1 && B[i] <= n) byB[B[i]].push_back(i);
        }
        dsuPar.resize(n + 1); dsuSz.assign(n + 1, 1); markCnt.assign(n + 1, 0);
        for (int i = 0; i <= n; i++) dsuPar[i] = i;
        hist.clear(); hist.reserve(2 * m);
        bool ok = solveNode(1, baseS);
        out += ok ? "1\n" : "0\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
