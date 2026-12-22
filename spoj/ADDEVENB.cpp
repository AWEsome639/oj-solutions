#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<int> a(n), parity(n);
    for(int i=0;i<n;++i) {
        scanf("%d", &a[i]);
        parity[i]=a[i]&1;
    }
    vector<int> cnt(2, 0);
    ll ans = 0;
    for(int i=0;i<n;++i) {
        ans += cnt[parity[i]];
        cnt[parity[i]]++;
        if(i>=k) cnt[parity[i-k]]--;
    }
    printf("%lld\n", ans);
    return 0;
}