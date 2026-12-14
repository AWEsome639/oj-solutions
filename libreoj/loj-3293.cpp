#include <bits/stdc++.h>
using namespace std;

int N;
long long L;
vector<long long> X, Y;

bool cover(double R) {
    double cov = 0.0;
    double R2 = R * R;
    for (int i = 0; i < N; i++) {
        double y = (double)Y[i];
        if (y * y > R2 + 1e-12) continue;
        double half = sqrt(max(0.0, R2 - y * y));
        double lo = (double)X[i] - half;
        double hi = (double)X[i] + half;
        if (lo > cov + 1e-9) return false;
        if (hi > cov) cov = hi;
        if (cov >= L - 1e-9) return true;
    }
    return cov >= L - 1e-9;
}

int main() {
    scanf("%d %lld", &N, &L);
    X.resize(N); Y.resize(N);
    double hi = 0.0;
    for (int i = 0; i < N; i++) {
        scanf("%lld %lld", &X[i], &Y[i]);
        hi = max(hi, fabs((double)Y[i]));
        hi = max(hi, fabs((double)X[i]));
    }
    hi = max(hi, (double)L) + 1.0;
    double lo = 0.0;
    for (int it = 0; it < 70; it++) {
        double mid = (lo + hi) * 0.5;
        if (cover(mid)) hi = mid; else lo = mid;
    }
    printf("%.6f\n", hi);
    return 0;
}
// Time: O(N log eps), Memory: O(N)
