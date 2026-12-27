#include <bits/stdc++.h>
using namespace std;

const char* dirs[4] = {"North", "East", "South", "West"};

// total number of moves in blocks 0..b-1
// block lengths: 1,1,2,2,3,3,...
long long C(long long b) {
    long long q = b / 2;
    if (b % 2 == 0) return q * (q + 1);
    return (q + 1) * (q + 1);
}

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        long long n;
        scanf("%lld", &n);
        long long k = n + 1;
        long long lo = 0, hi = 200000;
        while (lo < hi) {
            long long mid = (lo + hi) / 2;
            if (C(mid) >= k) hi = mid;
            else lo = mid + 1;
        }
        long long b = lo - 1;
        printf("%s\n", dirs[b % 4]);
    }
    return 0;
}
