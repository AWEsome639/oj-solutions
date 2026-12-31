#include <cstdio>
#include <vector>
#include <algorithm>
#include <set>
int main(){
    long long N;
    while (scanf("%lld", &N) == 1) {
        if (N == -1) break;
        long long cnt = N - 1;
        std::vector<long long> a(cnt);
        std::set<long long> present;
        long long i;
        long long S = 0;
        for (i = 0; i < cnt; i++) { scanf("%lld", &a[i]); S += a[i]; }
        std::sort(a.begin(), a.end());
        for (i = 0; i < cnt; i++) present.insert(a[i]);
        long long m = (N - 1) / 2;
        long long left = a[m-1], right = a[m];
        int ans = 0;
        long long xA = N * right - S;
        if (xA > right && present.find(xA) == present.end()) ans++;
        long long xB = N * left - S;
        if (xB < left && present.find(xB) == present.end()) ans++;
        if (S % (N - 1) == 0) {
            long long xC = S / (N - 1);
            if (xC > left && xC < right) ans++;
        }
        printf("%d\n", ans);
    }
    return 0;
}
