#include <cstdio>

const int NMAX = 200005;

int n;
long long len[NMAX];
long long pieces[NMAX];
long long pref[NMAX];

int main() {
    scanf("%d", &n);
    for (int i = 0; i < n; ++i) scanf("%lld", &len[i]);
    for (int i = 0; i < n; ++i) {
        long long x = len[i];
        int two = 0;
        while (x % 2 == 0) {
            x /= 2;
            ++two;
        }
        len[i] = x;
        pieces[i] = 1LL << two;
    }
    pref[0] = 0;
    for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + pieces[i];
    int q;
    scanf("%d", &q);
    while (q--) {
        long long x;
        scanf("%lld", &x);
        int lo = 0, hi = n - 1, pos = 0;
        while (lo <= hi) {
            int mid = (lo + hi) >> 1;
            if (pref[mid + 1] >= x) {
                pos = mid;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }
        printf("%lld\n", len[pos]);
    }
    return 0;
}
