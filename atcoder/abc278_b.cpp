#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int H, M;
    if (!(cin >> H >> M)) return 0;
    const int DAY = 24 * 60;
    int start = H * 60 + M;
    for (int step = 0; step < DAY; ++step) {
        int t = (start + step) % DAY;
        int h = t / 60, m = t % 60;
        int A = h / 10, B = h % 10, C = m / 10, D = m % 10;
        // Reading after swapping the top-right digit C and bottom-left digit B.
        int nh = A * 10 + C;
        int nm = B * 10 + D;
        if (nh <= 23 && nm <= 59) {
            cout << h << " " << m << "\n";
            return 0;
        }
    }
    return 0;
}
