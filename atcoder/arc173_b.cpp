#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<long long> x(N), y(N);
    for (int i = 0; i < N; i++) scanf("%lld %lld", &x[i], &y[i]);
    int maxLine = 1;
    for (int i = 0; i < N; i++) {
        vector<pair<long long, long long>> sl;
        sl.reserve(N);
        for (int j = 0; j < N; j++) {
            if (j == i) continue;
            long long dx = x[j] - x[i], dy = y[j] - y[i];
            long long g = std::gcd(std::llabs(dx), std::llabs(dy));
            dx /= g; dy /= g;
            if (dx < 0 || (dx == 0 && dy < 0)) { dx = -dx; dy = -dy; }
            sl.push_back({dx, dy});
        }
        sort(sl.begin(), sl.end());
        int run = 1;
        for (size_t k = 1; k <= sl.size(); k++) {
            if (k < sl.size() && sl[k] == sl[k - 1]) run++;
            else { if (run + 1 > maxLine) maxLine = run + 1; run = 1; }
        }
    }
    int ans = min(N / 3, N - maxLine);
    printf("%d\n", ans);
    return 0;
}
