#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<pair<int, int>> points(N);
    for (int i = 0; i < N; ++i) {
        cin >> points[i].first >> points[i].second;
    }
    double max_dist = 0.0;
    // Compare all pairs
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            int dx = points[i].first - points[j].first;
            int dy = points[i].second - points[j].second;
            double dist = sqrt(dx * dx + dy * dy);
            if (dist > max_dist) {
                max_dist = dist;
            }
        }
    }
    // Print with sufficient precision
    cout << fixed << setprecision(10) << max_dist << endl;
    return 0;
}
