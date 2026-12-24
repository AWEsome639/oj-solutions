#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read number of points
    int N;
    cin >> N;
    vector<pair<int, int>> points(N);
    for (int i = 0; i < N; ++i) {
        cin >> points[i].first >> points[i].second;
    }
    int ans = 0;
    // Check all pairs (i, j) with i < j
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            int dx = points[j].first - points[i].first;
            int dy = points[j].second - points[i].second;
            // Slope is dy/dx, dx != 0
            // Condition: -1 <= dy/dx <= 1
            // That is: -|dx| <= dy <= |dx|
            // But need to be careful with sign of dx
            // To avoid floating point, check: dy <= dx and dy >= -dx if dx > 0
            // Or dy >= dx and dy <= -dx if dx < 0
            if (dx > 0) {
                if (dy >= -dx && dy <= dx) ++ans;
            } else if (dx < 0) {
                if (dy <= -dx && dy >= dx) ++ans;
            }
        }
    }
    cout << ans << endl;
    return 0;
}
