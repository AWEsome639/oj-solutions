#include <bits/stdc++.h>
using namespace std;
int main(){
    int n; scanf("%d",&n);
    vector<int> a(n+1);
    int mx=0;
    vector<vector<int>> by(100002);
    for(int i=1;i<=n;i++){
        scanf("%d",&a[i]);
        by[a[i]].push_back(i);
        mx=max(mx,a[i]);
    }
    long long ans=0;
    int active=0, best=0;
    for(int r=mx;r>=1;r--){
        for(int x:by[r]){ active++; best=max(best,x); }
        ans += (long long)active*best;
    }
    printf("%lld\n",ans);
    return 0;
}
// Time: O(N + max a_i), Memory: O(N + max a_i)
