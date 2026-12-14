#include <bits/stdc++.h>
using namespace std;
struct Job { long long a, b; };
int main() {
    int Tc;
    scanf("%d", &Tc);
    while (Tc--) {
        int n;
        scanf("%d", &n);
        long long a1, xa, ya, za;
        long long b1, xb, yb, zb;
        scanf("%lld %lld %lld %lld", &a1, &xa, &ya, &za);
        scanf("%lld %lld %lld %lld", &b1, &xb, &yb, &zb);
        vector<Job> F, B;
        F.reserve(n); B.reserve(n);
        long long a = a1, b = b1;
        long long sumA = 0;
        for (int i = 1; i <= n; i++) {
            sumA += a;
            if (a <= b) F.push_back({a, b});
            else B.push_back({a, b});
            if (i < n) {
                a = (a * xa + ya) % za + 1;
                b = (b * xb + yb) % zb + 1;
            }
        }
        sort(F.begin(), F.end(), [](const Job &x, const Job &y) { return x.a < y.a; });
        sort(B.begin(), B.end(), [](const Job &x, const Job &y) { return x.b > y.b; });
        long long t = 0;
        for (size_t i = 0; i < F.size(); i++) {
            t = F[i].b + max(t - F[i].a, 0LL);
        }
        for (size_t i = 0; i < B.size(); i++) {
            t = B[i].b + max(t - B[i].a, 0LL);
        }
        printf("%lld\n", sumA + t);
    }
    return 0;
}
// Time: O(n log n), Memory: O(n)
