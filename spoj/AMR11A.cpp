#include <bits/stdc++.h>
using namespace std;
static long long req[505][505];
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int R, C;
        scanf("%d %d", &R, &C);
        for (int i = 0; i < R; ++i)
            for (int j = 0; j < C; ++j) scanf("%lld", &req[i][j]);
        for (int i = R - 1; i >= 0; --i) {
            for (int j = C - 1; j >= 0; --j) {
                long long need;
                if (i == R - 1 && j == C - 1) need = 1;
                else if (i == R - 1) need = req[i][j + 1];
                else if (j == C - 1) need = req[i + 1][j];
                else need = min(req[i + 1][j], req[i][j + 1]);
                long long val = req[i][j];
                long long r = need - val;
                if (r < 1) r = 1;
                req[i][j] = r;
            }
        }
        out += to_string(req[0][0]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
