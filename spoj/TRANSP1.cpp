#include <bits/stdc++.h>
using namespace std;
static const double NEG = -1e300;

static vector<double> combineKnap(const vector<double> &a, const vector<double> &b, int M) {
    vector<double> res(M + 1, NEG);
    for (int i = 0; i <= M; i++) {
        if (a[i] <= NEG / 2) continue;
        for (int j = 0; i + j <= M; j++) {
            if (b[j] <= NEG / 2) continue;
            double v = a[i] + b[j];
            if (v > res[i + j]) res[i + j] = v;
        }
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    double k;
    while (cin >> N >> M >> k) {
        vector<int> S(N + 1);
        for (int i = 1; i <= N; i++) cin >> S[i];
        vector<double> C(N + 1);
        for (int i = 1; i <= N; i++) cin >> C[i];

        vector<vector<int> > ch(N + 1);
        for (int x = 2; x <= N; x++) ch[S[x]].push_back(x);
        vector<int> depth(N + 1, 0), order;
        order.reserve(N);
        order.push_back(1);
        for (size_t idx = 0; idx < order.size(); idx++) {
            int u = order[idx];
            for (int v : ch[u]) {
                depth[v] = depth[u] + 1;
                order.push_back(v);
            }
        }
        // path from root 1 to v1 = S[1]
        vector<int> path;
        int v1 = S[1];
        for (int x = v1; x != 1; x = S[x]) path.push_back(x);
        reverse(path.begin(), path.end());
        int D1 = (int)path.size();
        vector<char> onPath(N + 1, 0);
        onPath[1] = 1;
        for (int x : path) onPath[x] = 1;

        vector<double> powk(N + 3, 1.0);
        for (int i = 1; i < (int)powk.size(); i++) powk[i] = powk[i - 1] * k;

        // U[u][d][m]: u unselected, final depth(u)=d, m selected nodes in subtree.
        // Sel[u][m]: u selected (reparent to root), m selected nodes in subtree.
        vector<vector<vector<double> > > U(N + 1);
        vector<vector<double> > Sel(N + 1, vector<double>(M + 1, NEG));

        for (int oi = N - 1; oi >= 0; oi--) {
            int u = order[oi];
            U[u].assign(depth[u] + 1, vector<double>(M + 1, NEG));
            for (int d = 1; d <= depth[u]; d++) {
                vector<double> cur(M + 1, NEG);
                cur[0] = C[u] * powk[d];
                for (int v : ch[u]) {
                    if (onPath[u] && onPath[v]) continue;
                    vector<double> opt(M + 1, NEG);
                    for (int m = 0; m <= M; m++) {
                        double best = Sel[v][m];
                        if (d + 1 <= depth[v]) best = max(best, U[v][d + 1][m]);
                        opt[m] = best;
                    }
                    cur = combineKnap(cur, opt, M);
                }
                U[u][d] = cur;
            }
            if (u != 1) {
                vector<double> cur(M + 1, NEG);
                cur[0] = C[u] * powk[1];
                for (int v : ch[u]) {
                    if (onPath[u] && onPath[v]) continue;
                    vector<double> opt(M + 1, NEG);
                    for (int m = 0; m <= M; m++) {
                        double best = Sel[v][m];
                        if (2 <= depth[v]) best = max(best, U[v][2][m]);
                        opt[m] = best;
                    }
                    cur = combineKnap(cur, opt, M);
                }
                for (int m = 0; m < M; m++) {
                    if (cur[m] > NEG / 2) Sel[u][m + 1] = cur[m];
                }
            }
        }

        // offAgg[idx][d][m]: non-path children contribution for path node pathnodes[idx]
        vector<int> pathnodes;
        pathnodes.push_back(1);
        for (int x : path) pathnodes.push_back(x);
        int P = (int)pathnodes.size();
        vector<vector<vector<double> > > offAgg(P);
        for (int idx = 0; idx < P; idx++) {
            int u = pathnodes[idx];
            int dmax = depth[u];
            offAgg[idx].assign(dmax + 1, vector<double>(M + 1, NEG));
            for (int d = 0; d <= dmax; d++) {
                vector<double> cur(M + 1, NEG);
                cur[0] = 0.0;
                for (int v : ch[u]) {
                    if (onPath[u] && onPath[v]) continue;
                    vector<double> opt(M + 1, NEG);
                    for (int m = 0; m <= M; m++) {
                        double best = Sel[v][m];
                        if (d + 1 <= depth[v]) best = max(best, U[v][d + 1][m]);
                        opt[m] = best;
                    }
                    cur = combineKnap(cur, opt, M);
                }
                offAgg[idx][d] = cur;
            }
        }

        // Path DP: dp[d][m] = max numerator for processed path nodes, last node depth d.
        vector<vector<double> > dp(D1 + 1, vector<double>(M + 1, NEG));
        for (int m = 0; m <= M; m++) {
            if (offAgg[0][0][m] > NEG / 2) {
                dp[0][m] = C[1] * powk[0] + offAgg[0][0][m];
            }
        }
        for (int idx = 1; idx <= D1; idx++) {
            int u = pathnodes[idx];
            vector<vector<double> > ndp(D1 + 1, vector<double>(M + 1, NEG));
            for (int pd = 0; pd <= idx - 1; pd++) {
                for (int pm = 0; pm <= M; pm++) {
                    double baseVal = dp[pd][pm];
                    if (baseVal <= NEG / 2) continue;
                    // u not selected
                    int dn = pd + 1;
                    if (dn <= idx && dn <= depth[u]) {
                        double addC = C[u] * powk[dn];
                        for (int b = 0; pm + b <= M; b++) {
                            if (offAgg[idx][dn][b] <= NEG / 2) continue;
                            double v = baseVal + addC + offAgg[idx][dn][b];
                            if (v > ndp[dn][pm + b]) ndp[dn][pm + b] = v;
                        }
                    }
                    // u selected
                    if (pm + 1 <= M) {
                        int dn2 = 1;
                        if (dn2 <= depth[u]) {
                            double addC = C[u] * powk[1];
                            for (int b = 0; pm + 1 + b <= M; b++) {
                                if (offAgg[idx][dn2][b] <= NEG / 2) continue;
                                double v = baseVal + addC + offAgg[idx][dn2][b];
                                if (v > ndp[dn2][pm + 1 + b]) ndp[dn2][pm + 1 + b] = v;
                            }
                        }
                    }
                }
            }
            dp.swap(ndp);
        }
        double ans = -1e300;
        for (int t = 1; t <= D1; t++) {
            double denom = 1.0 - powk[t + 1];
            if (denom < 1e-15) continue;
            for (int m = 0; m <= M; m++) {
                if (dp[t][m] <= NEG / 2) continue;
                double val = dp[t][m] / denom;
                if (val > ans) ans = val;
            }
        }
        if (ans < 0) ans = 0;
        cout << fixed << setprecision(2) << ans << '\n';
    }
    return 0;
}
