#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    const double PI = acos(-1.0);
    string out;
    char buf[64];
    while (T--) {
        int N, F;
        scanf("%d %d", &N, &F);
        vector<double> area(N);
        double hi = 0;
        for (int i = 0; i < N; i++) {
            int r;
            scanf("%d", &r);
            area[i] = PI * (double)r * (double)r;
            if (area[i] > hi) hi = area[i];
        }
        int persons = F + 1;
        double lo = 0;
        for (int it = 0; it < 100; it++) {
            double mid = (lo + hi) / 2.0;
            if (mid <= 0) { lo = mid; continue; }
            long long cnt = 0;
            for (int i = 0; i < N; i++) {
                cnt += (long long)(area[i] / mid);
                if (cnt >= persons) break;
            }
            if (cnt >= persons) lo = mid;
            else hi = mid;
        }
        snprintf(buf, sizeof(buf), "%.4f\n", lo);
        out += buf;
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
