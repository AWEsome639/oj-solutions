#include <bits/stdc++.h>
using namespace std;

struct Point {
    int x, y, z;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<Point> pts(n);
        for (int i = 0; i < n; ++i) {
            cin >> pts[i].x >> pts[i].y >> pts[i].z;
        }

        // collect candidate Y values: all distinct y < M, plus M
        const int M = 1000000;
        vector<int> ys;
        for (auto &p : pts) {
            if (p.y < M) ys.push_back(p.y);
        }
        ys.push_back(M);
        sort(ys.begin(), ys.end());
        ys.erase(unique(ys.begin(), ys.end()), ys.end());

        // sort points by x ascending
        vector<Point> sorted = pts;
        sort(sorted.begin(), sorted.end(), [](const Point &a, const Point &b) {
            return a.x < b.x;
        });

        long long bestVol = -1;
        int bestX = 1, bestY = 1, bestZ = 1;

        for (int Y : ys) {
            // active points: y < Y
            // process groups of x < M in increasing order
            int minZ = INT_MAX;
            int i = 0;
            int sz = (int)sorted.size();

            while (i < sz) {
                int xg = sorted[i].x;
                if (xg >= M) break; // x == M or larger not active

                // before processing group, candidate X = xg
                int Z = (minZ == INT_MAX) ? M : minZ;
                long long vol = 1LL * xg * Y * Z;
                if (vol > bestVol) {
                    bestVol = vol;
                    bestX = xg;
                    bestY = Y;
                    bestZ = Z;
                }

                // process all points with this x
                while (i < sz && sorted[i].x == xg) {
                    if (sorted[i].y < Y) {
                        minZ = min(minZ, sorted[i].z);
                    }
                    ++i;
                }
            }

            // after all groups with x < M, candidate X = M
            int Z = (minZ == INT_MAX) ? M : minZ;
            long long vol = 1LL * M * Y * Z;
            if (vol > bestVol) {
                bestVol = vol;
                bestX = M;
                bestY = Y;
                bestZ = Z;
            }
        }

        cout << bestX << " " << bestY << " " << bestZ << "\n";
    }

    return 0;
}
