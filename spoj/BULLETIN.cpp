#include <bits/stdc++.h>
using namespace std;
struct Rect { int xl, yl, xh, yh; };
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    while (cin >> n) {
        if (n == 0) break;
        long long w, h;
        cin >> w >> h;
        vector<Rect> rs(n);
        vector<long long> xs, ys;
        xs.push_back(0); xs.push_back(w);
        ys.push_back(0); ys.push_back(h);
        for (int i = 0; i < n; i++) {
            cin >> rs[i].xl >> rs[i].yl >> rs[i].xh >> rs[i].yh;
            xs.push_back(rs[i].xl); xs.push_back(rs[i].xh);
            ys.push_back(rs[i].yl); ys.push_back(rs[i].yh);
        }
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());
        sort(ys.begin(), ys.end());
        ys.erase(unique(ys.begin(), ys.end()), ys.end());
        int nx = (int)xs.size(), ny = (int)ys.size();
        vector<vector<int>> diff(nx + 1, vector<int>(ny + 1, 0));
        auto idx = [&](const vector<long long>& v, long long val) {
            return (int)(lower_bound(v.begin(), v.end(), val) - v.begin());
        };
        for (auto &r : rs) {
            int x1 = idx(xs, r.xl), x2 = idx(xs, r.xh);
            int y1 = idx(ys, r.yl), y2 = idx(ys, r.yh);
            diff[x1][y1]++;
            diff[x2][y1]--;
            diff[x1][y2]--;
            diff[x2][y2]++;
        }
        for (int i = 0; i < nx; i++)
            for (int j = 0; j < ny; j++) {
                if (i) diff[i][j] += diff[i - 1][j];
                if (j) diff[i][j] += diff[i][j - 1];
                if (i && j) diff[i][j] -= diff[i - 1][j - 1];
            }
        long long uncovered = 0, maxArea = 0;
        int maxDepth = 0;
        for (int i = 0; i + 1 < nx; i++) {
            for (int j = 0; j + 1 < ny; j++) {
                int cov = diff[i][j];
                long long area = (xs[i + 1] - xs[i]) * (ys[j + 1] - ys[j]);
                if (cov == 0) uncovered += area;
                if (cov > maxDepth) { maxDepth = cov; maxArea = area; }
                else if (cov == maxDepth) maxArea += area;
            }
        }
        cout << uncovered << ' ' << maxDepth << ' ' << maxArea << '\n';
    }
    return 0;
}
