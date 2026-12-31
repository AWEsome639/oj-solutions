#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        scanf("%d", &n);
        vector<long long> a(n);
        for (int i = 0; i < n; i++) scanf("%lld", &a[i]);
        sort(a.begin(), a.end());
        long long total = 0;
        for (long long v : a) total += v;
        long long gain = 0;
        int neg = 0;
        while (neg < n && a[neg] < 0) neg++;
        int zeros = 0;
        for (int i = neg; i < n && a[i] == 0; i++) zeros++;
        int posStart = neg + zeros;
        // pair negatives: most negative two first
        int i = 0;
        for (; i + 1 < neg; i += 2) gain += a[i] * a[i + 1] - a[i] - a[i + 1];
        if (i < neg) { // one negative left, the largest (closest to zero)
            if (zeros > 0) gain += 0 * a[i] - 0 - a[i];
        }
        // positives >= 2: largest two first
        vector<long long> p;
        for (int k = posStart; k < n; k++) if (a[k] >= 2) p.push_back(a[k]);
        sort(p.rbegin(), p.rend());
        for (size_t k = 0; k + 1 < p.size(); k += 2) gain += p[k] * p[k + 1] - p[k] - p[k + 1];
        printf("%lld\n", total + gain);
    }
    return 0;
}
