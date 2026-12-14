#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<long long> a(n);
    long long sum = 0;
    for (int i = 0; i < n; i++) {
        scanf("%lld", &a[i]);
        sum += a[i];
    }
    int q;
    scanf("%d", &q);
    int sh = 0;
    while (q--) {
        int op;
        scanf("%d", &op);
        if (op == 1) {
            int i;
            long long x;
            scanf("%d %lld", &i, &x);
            int pos = ((i - 1 + sh) % n + n) % n;
            sum += x - a[pos];
            a[pos] = x;
        } else {
            int k;
            scanf("%d", &k);
            sh = ((sh - k) % n + n) % n;
        }
        printf("%lld\n", sum);
    }
    return 0;
}
// Time: O(n+q), Memory: O(n)
