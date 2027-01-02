#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<long long> a(n);
    for (int i = 0; i < n; ++i) scanf("%lld", &a[i]);
    sort(a.begin(), a.end());

    long long ans = 0;
    long long cnt = 0;
    long long sum = 0;
    int i = 0;
    while (i < n) {
        int j = i;
        while (j < n && a[j] == a[i]) ++j;
        long long c = j - i;
        long long x = a[i];
        ans += c * (cnt * x - sum);
        cnt += c;
        sum += c * x;
        i = j;
    }
    printf("%lld\n", ans);
    return 0;
}
