#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<int> a(n);
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);

    double ans = 0;
    double sumq = 0, prod = 1;
    int r = 0;
    for (int l = 0; l < n; l++) {
        while (r < n && sumq < 1.0) {
            double p = a[r] / 1000000.0;
            double q = p / (1.0 - p);
            sumq += q;
            prod *= (1.0 - p);
            r++;
        }
        ans = max(ans, prod * sumq);
        // remove l
        double p = a[l] / 1000000.0;
        double q = p / (1.0 - p);
        sumq -= q;
        prod /= (1.0 - p);
    }
    long long out = (long long)floor(ans * 1000000.0 + 1e-9);
    printf("%lld\n", out);
    return 0;
}
// Time: O(n), Memory: O(n)
