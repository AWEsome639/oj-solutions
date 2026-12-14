#include <bits/stdc++.h>
using namespace std;

int main(){
    freopen("candy.in", "r", stdin);
    freopen("candy.out", "w", stdout);
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; long long m;
    cin >> n >> m;
    vector<long long> x(n), xs(n);
    long long sMin = LLONG_MAX;
    for(int i=0;i<n;i++){
        long long y;
        cin >> x[i] >> y;
        xs[i]=x[i];
        sMin=min(sMin,x[i]+y);
    }
    sort(xs.begin(),xs.end());
    long long pref=0, ans=0;
    for(int q=0;q<=n;q++){
        if(pref>m) break;
        long long left=m-pref;
        long long pairs=left/sMin;
        ans=max(ans, q+2*pairs);
        if(q<n) pref+=xs[q];
    }
    cout << ans << "\n";
    return 0;
}
// Time: O(n log n), Memory: O(n)
