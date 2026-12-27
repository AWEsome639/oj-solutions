#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int d;
    cin >> d;
    while (d--) {
        int n, r;
        cin >> n >> r;
        vector<int> xs, ys;
        xs.push_back(0);
        xs.push_back(n);
        ys.push_back(0);
        ys.push_back(n);
        vector<int> rect(4 * r);
        for (int i = 0; i < 4 * r; ++i) {
            cin >> rect[i];
        }
        for (int i = 0; i < r; ++i) {
            int x1 = rect[4 * i];
            int x2 = rect[4 * i + 1];
            int y1 = rect[4 * i + 2];
            int y2 = rect[4 * i + 3];
            xs.push_back(x1);
            xs.push_back(x2);
            ys.push_back(y1);
            ys.push_back(y2);
        }
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());
        sort(ys.begin(), ys.end());
        ys.erase(unique(ys.begin(), ys.end()), ys.end());
        int X = (int)xs.size() - 1;
        int Y = (int)ys.size() - 1;
        vector<vector<int>> diff(X + 1, vector<int>(Y + 1, 0));
        for (int i = 0; i < r; ++i) {
            int x1 = rect[4 * i];
            int x2 = rect[4 * i + 1];
            int y1 = rect[4 * i + 2];
            int y2 = rect[4 * i + 3];
            int l = (int)(lower_bound(xs.begin(), xs.end(), x1) - xs.begin());
            int rr = (int)(lower_bound(xs.begin(), xs.end(), x2) - xs.begin());
            int b = (int)(lower_bound(ys.begin(), ys.end(), y1) - ys.begin());
            int t = (int)(lower_bound(ys.begin(), ys.end(), y2) - ys.begin());
            diff[l][b] += 1;
            diff[rr][b] -= 1;
            diff[l][t] -= 1;
            diff[rr][t] += 1;
        }
        vector<vector<int>> cover(X, vector<int>(Y, 0));
        for (int i = 0; i < X; ++i) {
            for (int j = 0; j < Y; ++j) {
                int val = diff[i][j];
                if (i > 0) val += cover[i - 1][j];
                if (j > 0) val += cover[i][j - 1];
                if (i > 0 && j > 0) val -= cover[i - 1][j - 1];
                cover[i][j] = val;
            }
        }
        vector<int> colWidth(X);
        for (int i = 0; i < X; ++i) colWidth[i] = xs[i + 1] - xs[i];
        vector<int> rowHeight(Y);
        for (int j = 0; j < Y; ++j) rowHeight[j] = ys[j + 1] - ys[j];
        vector<int> h(X, 0);
        int best = 0;
        for (int j = 0; j < Y; ++j) {
            for (int i = 0; i < X; ++i) {
                if (cover[i][j] > 0) h[i] = 0;
                else h[i] += rowHeight[j];
            }
            for (int left = 0; left < X; ++left) {
                if (h[left] == 0) continue;
                int minH = h[left];
                int w = 0;
                for (int right = left; right < X; ++right) {
                    if (h[right] == 0) break;
                    minH = min(minH, h[right]);
                    w += colWidth[right];
                    best = max(best, minH * w);
                }
            }
        }
        cout << best << "\n";
    }
    return 0;
}
