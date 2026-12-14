#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin>>n;
    vector<pair<long long,int>> v(n);
    for(int i=0;i<n;i++){ cin>>v[i].first; v[i].second=i; }
    sort(v.begin(), v.end());
    vector<int> P(n+1,0);
    int mx=-1;
    for(int i=1;i<n;i++){
        mx=max(mx, v[i-1].second);
        P[i]=max(0, mx-i+1);
    }
    long long ans=0;
    for(int k=0;k<n;k++){
        int t=max(P[k],P[k+1]);
        ans+=max(1,t);
    }
    cout<<ans<<"\n";
    return 0;
}
// Time: O(N log N), Memory: O(N)
