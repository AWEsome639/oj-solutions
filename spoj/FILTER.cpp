#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int W0, H0;
    int caseNo = 0;
    while (cin >> W0 >> H0) {
        if (W0 == 0 && H0 == 0) break;
        vector<string> grid(H0);
        for (int i = 0; i < H0; i++) cin >> grid[i];
        // transpose if width > height
        int W, H;
        vector<string> g;
        if (W0 <= H0) {
            W = W0; H = H0; g = grid;
        } else {
            W = H0; H = W0;
            g.assign(H, string(W, '.'));
            for (int i = 0; i < H0; i++)
                for (int j = 0; j < W0; j++)
                    g[j][i] = grid[i][j];
        }
        int M = 1 << W;
        vector<int> outMask(H, 0);
        for (int r = 0; r < H; r++) {
            int m = 0;
            for (int c = 0; c < W; c++) if (g[r][c] == '#') m |= 1 << c;
            outMask[r] = m;
        }
        static unsigned char hsum[256][8];
        for (int m = 0; m < M; m++) {
            for (int j = 0; j < W; j++) {
                int s = 0;
                for (int d = -1; d <= 1; d++) {
                    int cc = j + d;
                    if (cc < 0) cc = 0;
                    if (cc >= W) cc = W - 1;
                    s += (m >> cc) & 1;
                }
                hsum[m][j] = (unsigned char)s;
            }
        }
        vector<int> pc(M, 0);
        for (int m = 0; m < M; m++) pc[m] = __builtin_popcount((unsigned)m);
        auto filterRow = [&](int a, int b, int c) -> int {
            int res = 0;
            for (int j = 0; j < W; j++) {
                if (hsum[a][j] + hsum[b][j] + hsum[c][j] >= 5) res |= 1 << j;
            }
            return res;
        };
        int minAns = 100, maxAns = -100;
        if (H == 1) {
            for (int a = 0; a < M; a++) {
                if (filterRow(a, a, a) == outMask[0]) {
                    minAns = min(minAns, pc[a]);
                    maxAns = max(maxAns, pc[a]);
                }
            }
        } else {
            int S = M * M;
            vector<int8_t> mn(S, 100), mx(S, -100);
            // initialize a = R0, b = R1, check row 0: filter(a,a,b)
            for (int a = 0; a < M; a++) {
                for (int b = 0; b < M; b++) {
                    if (filterRow(a, a, b) == outMask[0]) {
                        int v = pc[a] + pc[b];
                        mn[a * M + b] = (int8_t)v;
                        mx[a * M + b] = (int8_t)v;
                    }
                }
            }
            for (int r = 1; r <= H - 2; r++) {
                vector<int8_t> nmn(S, 100), nmx(S, -100);
                for (int a = 0; a < M; a++) {
                    for (int b = 0; b < M; b++) {
                        int idx = a * M + b;
                        if (mn[idx] > 64) continue;
                        int out = outMask[r];
                        int vmin = mn[idx], vmax = mx[idx];
                        for (int c = 0; c < M; c++) {
                            if (filterRow(a, b, c) != out) continue;
                            int nidx = b * M + c;
                            int nv = pc[c];
                            int a1 = vmin + nv, a2 = vmax + nv;
                            if (a1 < nmn[nidx]) nmn[nidx] = (int8_t)a1;
                            if (a2 > nmx[nidx]) nmx[nidx] = (int8_t)a2;
                        }
                    }
                }
                mn.swap(nmn); mx.swap(nmx);
            }
            for (int a = 0; a < M; a++) {
                for (int b = 0; b < M; b++) {
                    int idx = a * M + b;
                    if (mn[idx] > 64) continue;
                    if (filterRow(a, b, b) == outMask[H - 1]) {
                        minAns = min(minAns, (int)mn[idx]);
                        maxAns = max(maxAns, (int)mx[idx]);
                    }
                }
            }
        }
        cout << "Case " << (++caseNo) << ": ";
        if (minAns > 64) cout << "Impossible\n";
        else cout << (maxAns - minAns) << '\n';
    }
    return 0;
}
