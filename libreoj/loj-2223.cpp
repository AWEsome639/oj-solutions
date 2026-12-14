#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int S, N;
        cin >> S >> N;

        vector<int> W(S + 1), st(S + 1), en(S + 1);
        vector<vector<string>> piece(S + 1);
        int M = 0;
        for (int i = 1; i <= S; ++i) {
            cin >> W[i];
            piece[i].resize(N);
            for (int r = 0; r < N; ++r) cin >> piece[i][r];
            st[i] = M + 1;
            M += W[i];
            en[i] = M;
        }

        vector<int> a(M * N + 1, 0), sum(M * N + 1, 0);
        auto idx = [&](int r, int c) { return (c - 1) * N + r; };

        for (int i = 1; i <= S; ++i)
            for (int r = 1; r <= N; ++r)
                for (int k = 1; k <= W[i]; ++k) {
                    int c = st[i] + k - 1;
                    a[idx(r, c)] = piece[i][r - 1][k - 1] - '0';
                }

        for (int r = 1; r <= N; ++r)
            for (int c = 1; c <= M; ++c) {
                int v = a[idx(r, c)];
                sum[idx(r, c)] =
                    (r > 1 ? sum[idx(r - 1, c)] : 0) +
                    (c > 1 ? sum[idx(r, c - 1)] : 0) -
                    (r > 1 && c > 1 ? sum[idx(r - 1, c - 1)] : 0) + v;
            }

        auto black = [&](int r1, int r2, int c1, int c2) {
            return sum[idx(r2, c2)] -
                   (r1 > 1 ? sum[idx(r1 - 1, c2)] : 0) -
                   (c1 > 1 ? sum[idx(r2, c1 - 1)] : 0) +
                   (r1 > 1 && c1 > 1 ? sum[idx(r1 - 1, c1 - 1)] : 0);
        };

        // up[r][c] = top row of the maximal white run containing row r in column c
        vector<int> up(M * N + 1, 0);
        for (int c = 1; c <= M; ++c) {
            int prev = 0;
            for (int r = 1; r <= N; ++r) {
                if (a[idx(r, c)]) prev = r;
                up[idx(r, c)] = prev + 1;
            }
        }

        long long ans = 0;

        auto calc = [&](int l, int r) {
            if (l > r) return;
            int h = r - l + 1;

            // rectangles fully inside one piece
            for (int i = 1; i <= S; ++i) {
                int ret = 0;
                for (int c = st[i]; c <= en[i]; ++c) {
                    if (black(l, r, c, c) == 0) ++ret; else ret = 0;
                    ans = max(ans, (long long)h * ret);
                }
            }

            long long mid = 0;
            int Lw[2] = {0, 0}, Lid[2] = {0, 0};
            int Rw[2] = {0, 0}, Rid[2] = {0, 0};

            for (int i = 1; i <= S; ++i) {
                int mxl = 0;
                for (int c = st[i]; c <= en[i]; ++c) {
                    if (black(l, r, c, c) == 0) ++mxl; else break;
                }
                int mxr = 0;
                for (int c = en[i]; c >= st[i]; --c) {
                    if (black(l, r, c, c) == 0) ++mxr; else break;
                }

                if (mxl == W[i]) { mid += W[i]; continue; }

                if (mxl > Lw[0]) {
                    Lw[1] = Lw[0]; Lid[1] = Lid[0];
                    Lw[0] = mxl; Lid[0] = i;
                } else if (mxl > Lw[1]) {
                    Lw[1] = mxl; Lid[1] = i;
                }
                if (mxr > Rw[0]) {
                    Rw[1] = Rw[0]; Rid[1] = Rid[0];
                    Rw[0] = mxr; Rid[0] = i;
                } else if (mxr > Rw[1]) {
                    Rw[1] = mxr; Rid[1] = i;
                }
            }

            for (int p = 0; p < 2; ++p)
                for (int q = 0; q < 2; ++q)
                    if (Lid[p] != Rid[q])
                        ans = max(ans, (long long)h * (mid + Lw[p] + Rw[q]));
            ans = max(ans, (long long)h * (mid + Lw[0]));
            ans = max(ans, (long long)h * (mid + Rw[0]));
        };

        if (N < M) {
            for (int l = 1; l <= N; ++l)
                for (int r = l; r <= N; ++r)
                    calc(l, r);
        } else {
            for (int r = 1; r <= N; ++r)
                for (int c = 1; c <= M; ++c)
                    calc(up[idx(r, c)], r);
        }

        cout << ans << "\n";
    }
    return 0;
}
