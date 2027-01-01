#include <bits/stdc++.h>
using namespace std;

int main() {
    double A, B;
    if (scanf("%lf %lf", &A, &B) != 2) return 0;
    double W = min(A, B), H = max(A, B);
    double r = H / W;
    double ans;
    const double S3 = sqrt(3.0);
    if (r >= 2.0 / S3) {
        ans = 2.0 * W / S3;
    } else {
        double t = 2.0 * r - S3;      // tan(theta), theta in [0, 30 deg]
        double ct = 1.0 / sqrt(1.0 + t * t);
        ans = W / ct;
    }
    printf("%.15f\n", ans);
    return 0;
}
