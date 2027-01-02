#include <bits/stdc++.h>
using namespace std;
int main(){
    int N, X;
    scanf("%d %d", &N, &X);
    vector<double> dist(X + 1, 0.0);
    dist[0] = 1.0;
    for (int i = 0; i < N; i++) {
        int p;
        scanf("%d", &p);
        double pr = p / 100.0;
        vector<double> nd(X + 1, 0.0);
        for (int c = 0; c <= X; c++) {
            double v = dist[c];
            if (v == 0.0) continue;
            nd[c] += v * (1.0 - pr);
            int nc = min(X, c + 1);
            nd[nc] += v * pr;
        }
        dist.swap(nd);
    }
    double p0 = dist[0];
    vector<double> h(X + 1, 0.0);
    for (int j = 1; j <= X; j++) {
        double s = 1.0;
        for (int c = 1; c <= j - 1; c++) s += dist[c] * h[j - c];
        h[j] = s / (1.0 - p0);
    }
    printf("%.15f\n", h[X]);
    return 0;
}
