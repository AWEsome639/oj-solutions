#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int A, B;
        scanf("%d %d", &A, &B);
        vector<int> a(A);
        for (int i = 0; i < A; i++) scanf("%d", &a[i]);
        int l = 0, bestLen = 0;
        ll sum = 0, bestSum = 0;
        for (int r = 0; r < A; r++) {
            sum += a[r];
            while (sum > B && l <= r) {
                sum -= a[l];
                l++;
            }
            int len = r - l + 1;
            if (len > bestLen) {
                bestLen = len;
                bestSum = sum;
            } else if (len == bestLen && len > 0 && sum < bestSum) {
                bestSum = sum;
            }
        }
        printf("%lld %d\n", bestSum, bestLen);
    }
    return 0;
}
