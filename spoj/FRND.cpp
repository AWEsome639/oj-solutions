#include <bits/stdc++.h>
using namespace std;

// ASCII only comments
// For each bit position, count how many numbers have 0/1 at that bit
// For each bit, the number of pairs with different bits is cnt0 * cnt1
// Each such pair contributes (1 << bit) to the answer

int main() {
    int n;
    scanf("%d", &n);
    vector<int> a(n);
    for(int i=0;i<n;++i) scanf("%d", &a[i]);
    long long ans = 0;
    // 20 bits are enough for numbers < 1e6
    for(int bit=0;bit<20;++bit) {
        long long cnt0 = 0, cnt1 = 0;
        for(int i=0;i<n;++i) {
            if(a[i] & (1<<bit)) cnt1++;
            else cnt0++;
        }
        ans += cnt0 * cnt1 * (1LL << bit);
    }
    printf("%lld\n", ans);
    return 0;
}
