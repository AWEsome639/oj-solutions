#include <bits/stdc++.h>
using namespace std;

// EPS for floating point comparison
const double EPS = 1e-8;
const double PI = acos(-1);

int main() {
    cout << fixed << setprecision(10); // For safety, though output is integer
    while (true) {
        double x, y, r;
        cin >> x >> y >> r;
        if (r < 0) break;
        int N;
        cin >> N;
        vector<double> angles;
        for (int i = 0; i < N; ++i) {
            int px, py;
            cin >> px >> py;
            double dx = px - x, dy = py - y;
            double dist = sqrt(dx * dx + dy * dy);
            if (dist > r + EPS) continue; // Only consider points within radius
            double ang = atan2(dy, dx);
            if (ang < 0) ang += 2 * PI;
            angles.push_back(ang);
        }
        int M = angles.size();
        if (M == 0) {
            cout << "0\n";
            continue;
        }
        sort(angles.begin(), angles.end());
        // Duplicate with +2pi for wrap-around
        vector<double> all_angles = angles;
        for (int i = 0; i < M; ++i) {
            all_angles.push_back(angles[i] + 2 * PI);
        }
        int max_cnt = 0;
        int j = 0;
        for (int i = 0; i < M; ++i) {
            // Move j so that all_angles[j] <= all_angles[i] + PI + EPS
            while (j < i + M && all_angles[j] <= all_angles[i] + PI + EPS) {
                ++j;
            }
            max_cnt = max(max_cnt, j - i);
        }
        cout << max_cnt << '\n';
    }
    return 0;
}
