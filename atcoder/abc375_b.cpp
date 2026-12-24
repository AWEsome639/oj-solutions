#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    long long px = 0, py = 0;
    long double total = 0.0L;
    for (int i = 0; i < N; ++i) {
        long long x, y;
        cin >> x >> y;
        long long dx = x - px, dy = y - py;
        total += sqrtl((long double)dx * dx + (long double)dy * dy);
        px = x; py = y;
    }
    long long dx = -px, dy = -py;
    total += sqrtl((long double)dx * dx + (long double)dy * dy);
    printf("%.15Lf\n", total);
    return 0;
}
