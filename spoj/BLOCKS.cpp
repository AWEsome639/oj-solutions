#include <bits/stdc++.h>
using namespace std;
struct TwoSAT {
    int V;
    vector<int> head, to, nxt;
    TwoSAT(int vars) : V(vars) { head.assign(2 * V, -1); }
    void addEdge(int a, int b) {
        to.push_back(b); nxt.push_back(head[a]); head[a] = (int)to.size() - 1;
    }
    void addClause(int a, int b) { // (a or b), literal = 2*var + (true?0:1)
        addEdge(a ^ 1, b);
        addEdge(b ^ 1, a);
    }
    bool satisfiable() {
        int N = 2 * V;
        vector<char> used(N, 0);
        vector<int> order; order.reserve(N);
        vector<int> it(N, -1), st;
        st.reserve(N);
        // iterative DFS on head/to/nxt
        for (int s = 0; s < N; s++) {
            if (used[s]) continue;
            used[s] = 1; st.push_back(s); it[s] = head[s];
            while (!st.empty()) {
                int v = st.back();
                int e = it[v];
                bool pushed = false;
                while (e != -1) {
                    int w = to[e];
                    e = nxt[e];
                    if (!used[w]) {
                        it[v] = e ? e : -1;
                        // careful: store remaining e after consuming
                        it[v] = e;
                        used[w] = 1; it[w] = head[w];
                        st.push_back(w); pushed = true; break;
                    }
                }
                if (!pushed) {
                    it[v] = -1;
                    order.push_back(v);
                    st.pop_back();
                }
            }
        }
        // build reverse graph
        vector<int> rhead(N, -1), rto, rnxt;
        rto.reserve(to.size()); rnxt.reserve(to.size());
        for (int u = 0; u < N; u++) {
            for (int e = head[u]; e != -1; e = nxt[e]) {
                int w = to[e];
                rto.push_back(u); rnxt.push_back(rhead[w]); rhead[w] = (int)rto.size() - 1;
            }
        }
        vector<int> comp(N, -1);
        int cc = 0;
        vector<int> stk;
        for (int idx = N - 1; idx >= 0; idx--) {
            int s = order[idx];
            if (comp[s] != -1) continue;
            stk.clear(); stk.push_back(s); comp[s] = cc;
            while (!stk.empty()) {
                int v = stk.back(); stk.pop_back();
                for (int e = rhead[v]; e != -1; e = rnxt[e]) {
                    int w = rto[e];
                    if (comp[w] == -1) { comp[w] = cc; stk.push_back(w); }
                }
            }
            cc++;
        }
        for (int v = 0; v < V; v++) if (comp[2 * v] == comp[2 * v + 1]) return false;
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n;
        cin >> n;
        int cellsN = n * n;
        vector<int> P(cellsN), Q(cellsN);
        for (int i = 0; i < cellsN; i++) cin >> P[i];
        for (int i = 0; i < cellsN; i++) cin >> Q[i];
        // color multiset check
        vector<int> cntP(cellsN + 1, 0), cntQ(cellsN + 1, 0);
        for (int v : P) if (v >= 0 && v <= cellsN) cntP[v]++;
        for (int v : Q) if (v >= 0 && v <= cellsN) cntQ[v]++;
        bool same = (cntP == cntQ);
        if (!same) { cout << "no\n"; continue; }
        bool eq = true;
        for (int i = 0; i < cellsN; i++) if (P[i] != Q[i]) { eq = false; break; }
        if (eq) { cout << "0\n"; continue; }
        // check 1 step: rows permutable or columns permutable
        auto rowCheck = [&]() -> bool {
            vector<int> a(n), b(n);
            for (int r = 0; r < n; r++) {
                for (int c = 0; c < n; c++) { a[c] = P[r * n + c]; b[c] = Q[r * n + c]; }
                sort(a.begin(), a.end()); sort(b.begin(), b.end());
                if (a != b) return false;
            }
            return true;
        };
        auto colCheck = [&]() -> bool {
            vector<int> a(n), b(n);
            for (int c = 0; c < n; c++) {
                for (int r = 0; r < n; r++) { a[r] = P[r * n + c]; b[r] = Q[r * n + c]; }
                sort(a.begin(), a.end()); sort(b.begin(), b.end());
                if (a != b) return false;
            }
            return true;
        };
        if (rowCheck() || colCheck()) { cout << "1\n"; continue; }
        // positions of colors (count <= 2) in P and Q
        // store up to 2 positions as cell index (r*n+c)
        vector<array<int,2>> posP(cellsN + 1, array<int,2>{-1,-1});
        vector<array<int,2>> posQ(cellsN + 1, array<int,2>{-1,-1});
        for (int idx = 0; idx < cellsN; idx++) {
            int v = P[idx];
            if (posP[v][0] == -1) posP[v][0] = idx; else posP[v][1] = idx;
            v = Q[idx];
            if (posQ[v][0] == -1) posQ[v][0] = idx; else posQ[v][1] = idx;
        }
        // check two-step for a given intermediate cell rule: mode 0 => (x2,y1); mode 1 => (x1,y2)
        auto checkTwo = [&](int mode) -> bool {
            vector<char> forced(cellsN, 0);
            vector<pair<int,int>> clauses;
            vector<vector<int>> cellLits(cellsN);
            int mainVars = 0;
            auto getCells = [&](int color, int cellA[2], int cellB[2]) {
                int c1p = posP[color][0], c2p = posP[color][1];
                int r1p = c1p / n, k1p = c1p % n;
                int r1p2 = c2p / n, k1p2 = c2p % n;
                int q1 = posQ[color][0], q2 = posQ[color][1];
                int r2q = q1 / n, k2q = q1 % n;
                int r2q2 = q2 / n, k2q2 = q2 % n;
                if (mode == 0) {
                    cellA[0] = r2q * n + k1p; cellA[1] = r2q2 * n + k1p2;
                    cellB[0] = r2q2 * n + k1p; cellB[1] = r2q * n + k1p2;
                } else {
                    cellA[0] = r1p * n + k2q; cellA[1] = r1p2 * n + k2q2;
                    cellB[0] = r1p * n + k2q2; cellB[1] = r1p2 * n + k2q;
                }
            };
            // pass 1: forced cells from single colors and identical-option colors
            for (int color = 1; color <= cellsN; color++) {
                if (cntP[color] == 0) continue;
                if (cntP[color] == 1) {
                    int p = posP[color][0], q = posQ[color][0];
                    int r1 = p / n, k1 = p % n;
                    int r2 = q / n, k2 = q % n;
                    int cell = (mode == 0) ? (r2 * n + k1) : (r1 * n + k2);
                    if (forced[cell]) return false;
                    forced[cell] = 1;
                } else {
                    int A[2], B[2];
                    getCells(color, A, B);
                    bool sameSet = (min(A[0],A[1])==min(B[0],B[1]) && max(A[0],A[1])==max(B[0],B[1]));
                    if (sameSet) {
                        if (A[0] == A[1]) return false;
                        if (forced[A[0]] || forced[A[1]]) return false;
                        forced[A[0]] = forced[A[1]] = 1;
                    }
                }
            }
            // pass 2: variables with two distinct options
            for (int color = 1; color <= cellsN; color++) {
                if (cntP[color] != 2) continue;
                int A[2], B[2];
                getCells(color, A, B);
                bool sameSet = (min(A[0],A[1])==min(B[0],B[1]) && max(A[0],A[1])==max(B[0],B[1]));
                if (sameSet) continue;
                bool okA = (A[0] != A[1] && !forced[A[0]] && !forced[A[1]]);
                bool okB = (B[0] != B[1] && !forced[B[0]] && !forced[B[1]]);
                if (!okA && !okB) return false;
                int var = mainVars++;
                int litA = 2 * var;
                int litB = 2 * var + 1;
                if (!okA) {
                    clauses.push_back({litB, litB});
                    cellLits[B[0]].push_back(litB);
                    cellLits[B[1]].push_back(litB);
                } else if (!okB) {
                    clauses.push_back({litA, litA});
                    cellLits[A[0]].push_back(litA);
                    cellLits[A[1]].push_back(litA);
                } else {
                    cellLits[A[0]].push_back(litA);
                    cellLits[A[1]].push_back(litA);
                    cellLits[B[0]].push_back(litB);
                    cellLits[B[1]].push_back(litB);
                }
            }
            int totalVars = mainVars;
            for (int cell = 0; cell < cellsN; cell++) {
                auto& L = cellLits[cell];
                int k = (int)L.size();
                if (k <= 1) continue;
                if (k == 2) {
                    clauses.push_back({L[0] ^ 1, L[1] ^ 1});
                } else {
                    vector<int> sv(k - 1);
                    for (int i = 0; i < k - 1; i++) sv[i] = 2 * (totalVars++);
                    clauses.push_back({L[0] ^ 1, sv[0]});
                    for (int i = 1; i < k - 1; i++) {
                        clauses.push_back({L[i] ^ 1, sv[i]});
                        clauses.push_back({sv[i - 1] ^ 1, sv[i]});
                        clauses.push_back({L[i] ^ 1, sv[i - 1] ^ 1});
                    }
                    clauses.push_back({L[k - 1] ^ 1, sv[k - 2] ^ 1});
                }
            }
            if (totalVars == 0) return true;
            TwoSAT ts(totalVars);
            for (auto& cl : clauses) ts.addClause(cl.first, cl.second);
            return ts.satisfiable();
        };
        if (checkTwo(0) || checkTwo(1)) cout << "2\n";
        else cout << "3\n";
    }
    return 0;
}
