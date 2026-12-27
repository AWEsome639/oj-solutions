#include <bits/stdc++.h>
using namespace std;

// MAIN8B - Area of intersection of squares

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        // Use long long for all coordinates and lengths
        long long xL = LLONG_MIN, xR = LLONG_MAX;
        long long yL = LLONG_MIN, yR = LLONG_MAX;
        for (int i = 0; i < N; ++i) {
            long long X, Y, L;
            cin >> X >> Y >> L;
            xL = max(xL, X);
            xR = min(xR, X + L);
            yL = max(yL, Y);
            yR = min(yR, Y + L);
        }
        long long dx = xR - xL;
        long long dy = yR - yL;
        if (dx < 0) dx = 0;
        if (dy < 0) dy = 0;
        cout << dx * dy << '\n';
    }
    return 0;
}
