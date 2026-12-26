#include <bits/stdc++.h>
using namespace std;
static inline char conjc(char c) {
    if (c == 'b') return 'd';
    if (c == 'd') return 'b';
    if (c == 'p') return 'q';
    if (c == 'q') return 'p';
    return c;
}
int main() {
    int N;
    while (scanf("%d", &N) == 1) {
        static char S[1005], T[1005];
        scanf("%s %s", S, T);
        if (N == 0) { printf("0\n"); continue; }
        int W = N + 1;
        vector<int> lcpST(W * W, 0), lcpR(W * W, 0);
        // lcpST[i][j]: lcp of S[i..] and T[j..]
        for (int i = N - 1; i >= 0; i--) {
            for (int j = N - 1; j >= 0; j--) {
                if (S[i] == T[j]) lcpST[i * W + j] = 1 + lcpST[(i + 1) * W + (j + 1)];
            }
        }
        // lcpR[i][j]: lcp of conj(S[i]), conj(S[i-1]), ... and T[j], T[j+1], ...
        for (int i = 0; i < N; i++) {
            for (int j = N - 1; j >= 0; j--) {
                if (conjc(S[i]) == T[j]) {
                    lcpR[i * W + j] = 1 + (i > 0 && j + 1 <= N ? lcpR[(i - 1) * W + (j + 1)] : 0);
                }
            }
        }
        // next occurrence table for T: nxt[j][8]
        static int nxtPos[1005][8];
        for (int c = 0; c < 8; c++) nxtPos[N][c] = -1;
        auto idc = [](char c) -> int {
            if (c == 'b') return 0; if (c == 'd') return 1; if (c == 'o') return 2;
            if (c == 'p') return 3; if (c == 'q') return 4; if (c == 'v') return 5;
            if (c == 'w') return 6; return 7;
        };
        for (int j = N - 1; j >= 0; j--) {
            for (int c = 0; c < 8; c++) nxtPos[j][c] = nxtPos[j + 1][c];
            nxtPos[j][idc(T[j])] = j;
        }
        const int INF = 30000;
        // dp[rev][l][r]
        vector<short> dp0(N * N, -1), dp1(N * N, -1);
        function<int(int, int, int)> solve = [&](int l, int r, int rev) -> int {
            int L = r - l + 1;
            if (L <= 0) return 0;
            short &memo = (rev == 0) ? dp0[l * N + r] : dp1[l * N + r];
            if (memo != -1) return memo;
            int a = N - L;
            int p;
            char need;
            if (rev == 0) {
                p = lcpST[l * W + a];
                if (p > L) p = L;
                need = conjc(S[r]);
            } else {
                p = lcpR[r * W + a];
                if (p > L) p = L;
                need = S[l];
            }
            if (p == L) { memo = 0; return 0; }
            int best = INF;
            int cid = idc(need);
            int pos = nxtPos[a][cid];
            int limit = a + p;
            while (pos != -1 && pos <= limit) {
                int m = pos - a;
                int val;
                if (m == L - 1) val = 1;
                else if (rev == 0) {
                    int sub = solve(l + m, r - 1, 1);
                    val = (sub >= INF) ? INF : sub + 1;
                } else {
                    int sub = solve(l + 1, r - m, 0);
                    val = (sub >= INF) ? INF : sub + 1;
                }
                if (val < best) best = val;
                pos = nxtPos[pos + 1][cid];
            }
            memo = (short)best;
            return best;
        };
        int ans = solve(0, N - 1, 0);
        if (ans >= INF) printf("-1\n"); else printf("%d\n", ans);
    }
    return 0;
}
