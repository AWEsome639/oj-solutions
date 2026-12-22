#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for(int i=0; i<n; ++i) cin >> a[i];
    int l = 0, r = n-1, cnt = 0;
    while(l <= r && a[l] <= k) { ++cnt; ++l; }
    while(l <= r && a[r] <= k) { ++cnt; --r; }
    cout << cnt << endl;
    return 0;
}