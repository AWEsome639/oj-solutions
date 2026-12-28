#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int R, C, K;
    while (cin >> R >> C >> K) {
        if (R == 0 && C == 0 && K == 0) break;
        vector<string> g(R);
        for (int i = 0; i < R; ++i) cin >> g[i];
        if (R > C) {
            vector<string> t(C, string(R, ' '));
            for (int i = 0; i < R; ++i)
                for (int j = 0; j < C; ++j) t[j][i] = g[i][j];
            g.swap(t);
            swap(R, C);
        }
        vector<vector<unsigned char>> a(R, vector<unsigned char>(C));
        vector<int> rowSum(R, 0);
        for (int i = 0; i < R; ++i) {
            for (int j = 0; j < C; ++j) {
                a[i][j] = (g[i][j] == '.') ? 1 : 0;
                rowSum[i] += a[i][j];
            }
        }
        int best = R * C + 1;
        vector<int> col(C, 0);
        for (int top = 0; top < R && best != K; ++top) {
            fill(col.begin(), col.end(), 0);
            int total = 0;
            for (int bottom = top; bottom < R; ++bottom) {
                int height = bottom - top + 1;
                if (height >= best) break;
                for (int c = 0; c < C; ++c) col[c] += a[bottom][c];
                total += rowSum[bottom];
                if (total < K) continue;
                int l = 0, sum = 0;
                for (int r = 0; r < C; ++r) {
                    sum += col[r];
                    while (l <= r && sum - col[l] >= K) {
                        sum -= col[l];
                        ++l;
                    }
                    if (sum >= K) {
                        int area = height * (r - l + 1);
                        if (area < best) best = area;
                    }
                }
                if (best == K) break;
            }
        }
        cout << best << '\n';
    }
    return 0;
}
