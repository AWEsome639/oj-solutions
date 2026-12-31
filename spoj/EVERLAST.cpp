#include <bits/stdc++.h>
using namespace std;
int Cb[16][16];
int main(){
    for (int i = 0; i <= 15; i++){ Cb[i][0] = 1; for (int j = 1; j <= i; j++) Cb[i][j] = Cb[i-1][j-1] + (j <= i-1 ? Cb[i-1][j] : 0); }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 0; tc < T; tc++){
        int N, K; double P;
        scanf("%d %d %lf", &N, &K, &P);
        double q = 1.0 - P;
        if (N <= 0){ printf("0.00%%\n"); continue; }
        double qp[16], pp[16];
        qp[0] = 1; pp[0] = 1;
        for (int i = 1; i <= K; i++){ qp[i] = qp[i-1] * q; pp[i] = pp[i-1] * P; }
        auto g = [&](double x) -> double {
            double s = 0, xk = 1;
            for (int k = 0; k <= K; k++){
                s += (double)Cb[K][k] * qp[k] * pp[K-k] * xk;
                xk *= x;
            }
            return s - x;
        };
        double xstar;
        if (g(0.0) <= 0.0) xstar = 0.0;
        else {
            double lo = 0.0, hi = 1.0;
            for (int it = 0; it < 200; it++){
                double mid = 0.5 * (lo + hi);
                if (g(mid) > 0.0) lo = mid; else hi = mid;
            }
            xstar = hi;
        }
        double surv = 1.0 - pow(xstar, (double)N);
        if (surv < 0) surv = 0;
        printf("%.2f%%\n", 100.0 * surv);
    }
    return 0;
}
