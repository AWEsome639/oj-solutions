#include <bits/stdc++.h>
// ASCII only comments

using namespace std;

// Function to check if x is a perfect square
bool is_perfect_square(int x) {
    if (x < 0) return false;
    int r = (int)(sqrt(x) + 0.5);
    return r * r == x;
}

int main() {
    int N, D;
    cin >> N >> D;
    vector<vector<int>> points(N, vector<int>(D));
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < D; ++j) {
            cin >> points[i][j];
        }
    }
    int ans = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            int dist2 = 0;
            for (int k = 0; k < D; ++k) {
                int diff = points[i][k] - points[j][k];
                dist2 += diff * diff;
            }
            if (is_perfect_square(dist2)) {
                ++ans;
            }
        }
    }
    cout << ans << endl;
    return 0;
}
