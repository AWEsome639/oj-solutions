#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int w, h, n;
        scanf("%d %d %d", &w, &h, &n);
        vector<int> xs(n), ys(n);
        for (int i = 0; i < n; ++i) scanf("%d %d", &xs[i], &ys[i]);
        sort(xs.begin(), xs.end());
        sort(ys.begin(), ys.end());
        long long maxGapX = 0, maxGapY = 0;
        int prev = 0;
        for (int v : xs) { maxGapX = max(maxGapX, (long long)v - prev - 1); prev = v; }
        maxGapX = max(maxGapX, (long long)w - prev);
        prev = 0;
        for (int v : ys) { maxGapY = max(maxGapY, (long long)v - prev - 1); prev = v; }
        maxGapY = max(maxGapY, (long long)h - prev);
        out += to_string(maxGapX * maxGapY);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
