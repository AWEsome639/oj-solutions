#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N; cin >> N;
    vector<long long> a(N);
    for (int i=0;i<N;i++) cin >> a[i];
    if (N == 1){ cout << 0 << "\n"; return 0; }
    sort(a.begin(), a.end());
    vector<long long> pre(N+1, 0);
    for (int i=0;i<N;i++) pre[i+1] = pre[i] + a[i];
    long long ans;
    if (N % 2 == 0){
        int m = N/2;
        ans = 2*(pre[N]-pre[m]) - 2*pre[m] - (a[m] - a[m-1]);
    } else {
        int m = N/2;
        long long up = pre[N]-pre[m+1];
        long long low = pre[m];
        long long gap = min(a[m]-a[m-1], a[m+1]-a[m]);
        ans = 2*(up-low) - gap;
    }
    cout << ans << "\n";
    return 0;
}
