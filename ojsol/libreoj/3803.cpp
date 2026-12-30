// LOJ 3803 HEOI2013 vitamins
// A full rank: b_j = sum_i c_ij a_i ; replace a_i keeps full rank <=> c_ij != 0
// bipartite perfect matching, lexicographically smallest
#include <bits/stdc++.h>
using namespace std;

const double EPS = 1e-7;

int n;
vector<vector<int>> adj;

bool aug(int u, vector<bool>& vis, const vector<bool>& blockR,
         const vector<bool>& blockL, vector<int>& mr) {
    for (int v : adj[u]) {
        if (blockR[v] || vis[v]) continue;
        vis[v] = true;
        if (mr[v] == -1 || (!blockL[mr[v]] && aug(mr[v], vis, blockR, blockL, mr))) {
            mr[v] = u;
            return true;
        }
    }
    return false;
}

// perfect matching on left not in blockL, right not in blockR
bool perfect(const vector<bool>& blockL, const vector<bool>& blockR) {
    vector<int> mr(n, -1);
    int matched = 0, rem = 0;
    for (int u = 0; u < n; u++) {
        if (blockL[u]) continue;
        rem++;
        vector<bool> vis(n, false);
        if (aug(u, vis, blockR, blockL, mr)) matched++;
    }
    return matched == rem;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> n)) return 0;
    vector<vector<double>> A(n, vector<double>(n));
    vector<vector<double>> B(n, vector<double>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) cin >> A[i][j];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) cin >> B[i][j];

    // row vectors: solve A^T C = B^T ; G left = A^T, right = B^T
    vector<vector<double>> G(n, vector<double>(2 * n, 0));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) G[i][j] = A[j][i];
        for (int j = 0; j < n; j++) G[i][n + j] = B[j][i];
    }

    bool fullRank = true;
    for (int col = 0; col < n; col++) {
        int piv = col;
        double best = fabs(G[col][col]);
        for (int r = col + 1; r < n; r++) {
            if (fabs(G[r][col]) > best) { best = fabs(G[r][col]); piv = r; }
        }
        if (best < EPS) { fullRank = false; break; }
        swap(G[col], G[piv]);
        double div = G[col][col];
        for (int j = col; j < 2 * n; j++) G[col][j] /= div;
        for (int r = 0; r < n; r++) {
            if (r == col) continue;
            double f = G[r][col];
            if (fabs(f) < EPS) continue;
            for (int j = col; j < 2 * n; j++) G[r][j] -= f * G[col][j];
        }
    }

    if (!fullRank) { cout << "NIE\n"; return 0; }

    adj.assign(n, {});
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (fabs(G[i][n + j]) > EPS) adj[i].push_back(j);

    vector<bool> emptyL(n, false), emptyR(n, false);
    if (!perfect(emptyL, emptyR)) { cout << "NIE\n"; return 0; }

    // lexicographically smallest perfect matching
    vector<int> ans(n, -1);
    vector<bool> fixedL(n, false), fixedR(n, false);
    for (int i = 0; i < n; i++) {
        for (int j : adj[i]) {
            if (fixedR[j]) continue;
            vector<bool> bl = fixedL, br = fixedR;
            bl[i] = true; br[j] = true;
            if (perfect(bl, br)) {
                ans[i] = j;
                fixedL[i] = true; fixedR[j] = true;
                break;
            }
        }
    }

    cout << "TAK\n";
    for (int i = 0; i < n; i++) cout << ans[i] + 1 << "\n";
    return 0;
}
