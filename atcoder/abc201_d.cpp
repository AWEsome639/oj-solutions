#include <bits/stdc++.h>
using namespace std;

int main() {
    int H, W;
    scanf("%d %d", &H, &W);
    vector<string> g(H);
    for (int i = 0; i < H; i++) { char buf[4096]; scanf("%4095s", buf); g[i] = buf; }
    vector<int> dp((size_t)H * W, 0);
    auto at = [&](int i, int j) -> int& { return dp[(size_t)i * W + j]; };
    auto val = [&](int i, int j) -> int { return g[i][j] == '+' ? 1 : -1; };
    for (int i = H - 1; i >= 0; i--) {
        for (int j = W - 1; j >= 0; j--) {
            if (i == H - 1 && j == W - 1) { at(i, j) = 0; continue; }
            int best = INT_MIN;
            bool any = false;
            if (i + 1 < H) { int v = val(i + 1, j) - at(i + 1, j); if (!any || v > best) { best = v; any = true; } }
            if (j + 1 < W) { int v = val(i, j + 1) - at(i, j + 1); if (!any || v > best) { best = v; any = true; } }
            at(i, j) = any ? best : 0;
        }
    }
    int r = at(0, 0);
    if (r > 0) puts("Takahashi");
    else if (r < 0) puts("Aoki");
    else puts("Draw");
    return 0;
}
