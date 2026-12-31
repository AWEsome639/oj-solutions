#include <cstdio>
#include <cmath>
int main(){
    int T; if (scanf("%d", &T) != 1) return 0;
    while (T--){
        double P; int c; scanf("%lf %d", &P, &c);
        double target = log(P);
        double lo = 0.0, hi = 100.0;
        for (int it = 0; it < 300; it++){
            double mid = (lo + hi) / 2;
            if (mid <= 0){ lo = mid; continue; }
            double g = (1.0 + (double)c * mid) * log(mid);
            if (g < target) lo = mid; else hi = mid;
        }
        double N = (lo + hi) / 2;
        if (N < 1.0) N = 1.0;
        printf("%.6f\n", N);
    }
    return 0;
}
