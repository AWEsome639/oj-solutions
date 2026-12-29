#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    if (!(cin >> T)) return 0;
    cout << fixed << setprecision(4);
    while (T--) {
        int N, M;
        cin >> N >> M;
        vector<string> g(N);
        for (int i = 0; i < N; i++) cin >> g[i];
        auto val = [&](int r, int c) -> double { return g[r][c] == 'P' ? 0.0 : (double)(g[r][c] - '0'); };
        struct Branch { int l, r; double p; int exitCol; };
        // PV[r][c] branches (up to 2), E1[r][c], exits[r][c] branches with exit columns (also up to 2)
        vector<vector<double> > E1(N, vector<double>(M));
        vector<vector<vector<Branch> > > br(N, vector<vector<Branch> >(M));
        for (int r = 0; r < N; r++) {
            vector<double> pre(M + 1, 0.0);
            for (int c = 0; c < M; c++) pre[c + 1] = pre[c] + val(r, c);
            auto sumVal = [&](int l, int rr) -> double { return pre[rr + 1] - pre[l]; };
            for (int c = 0; c < M; c++) {
                if (r == N - 1 || g[r + 1][c] != 'P') {
                    Branch b; b.l = c; b.r = c; b.p = 1.0; b.exitCol = (r == N - 1) ? -1 : c;
                    br[r][c].push_back(b);
                    E1[r][c] = val(r, c);
                } else {
                    for (int dir = -1; dir <= 1; dir += 2) {
                        int cc = c;
                        while (true) {
                            cc += dir;
                            if (cc < 0 || cc >= M) break;
                            if (g[r + 1][cc] != 'P') break;
                        }
                        if (cc < 0) cc = 0;
                        if (cc >= M) cc = M - 1;
                        Branch b; b.l = min(c, cc); b.r = max(c, cc); b.p = 0.5;
                        b.exitCol = cc;
                        br[r][c].push_back(b);
                        E1[r][c] += 0.5 * sumVal(b.l, b.r);
                    }
                }
            }
        }
        // backward DP
        vector<vector<double> > nxt(M, vector<double>(M, 0.0)), cur(M, vector<double>(M, 0.0));
        for (int r = N - 1; r >= 0; r--) {
            vector<double> pre(M + 1, 0.0);
            for (int c = 0; c < M; c++) pre[c + 1] = pre[c] + val(r, c);
            auto sumVal = [&](int l, int rr) -> double { return pre[rr + 1] - pre[l]; };
            for (int c1 = 0; c1 < M; c1++) {
                for (int c2 = 0; c2 < M; c2++) {
                    double overlap = 0.0;
                    const vector<Branch>& b1 = br[r][c1];
                    const vector<Branch>& b2 = br[r][c2];
                    for (size_t i = 0; i < b1.size(); i++) {
                        for (size_t j = 0; j < b2.size(); j++) {
                            int l = max(b1[i].l, b2[j].l);
                            int rr = min(b1[i].r, b2[j].r);
                            if (l <= rr) overlap += b1[i].p * b2[j].p * sumVal(l, rr);
                        }
                    }
                    double total = E1[r][c1] + E1[r][c2] - overlap;
                    if (r != N - 1) {
                        double future = 0.0;
                        for (size_t i = 0; i < b1.size(); i++) {
                            for (size_t j = 0; j < b2.size(); j++) {
                                future += b1[i].p * b2[j].p * nxt[b1[i].exitCol][b2[j].exitCol];
                            }
                        }
                        total += future;
                    }
                    cur[c1][c2] = total;
                }
            }
            nxt.swap(cur);
        }
        double best = 0.0;
        for (int c1 = 0; c1 < M; c1++)
            for (int c2 = 0; c2 < M; c2++)
                if (nxt[c1][c2] > best) best = nxt[c1][c2];
        if (best < 0) best = 0;
        cout << best << "\n";
    }
    return 0;
}
