#include <bits/stdc++.h>
using namespace std;
int main(){
    int n;
    scanf("%d",&n);
    vector<long long> w(n+1);
    for(int i=1;i<=n;i++) scanf("%lld",&w[i]);
    vector<vector<int>> ch(n+1);
    for(int i=2;i<=n;i++){int p; scanf("%d",&p); ch[p].push_back(i);}
    vector<int> dep(n+1,0), sz(n+1,0), order;
    order.reserve(n);
    vector<int> stk;
    stk.push_back(1);
    while(!stk.empty()){
        int u=stk.back(); stk.pop_back();
        order.push_back(u);
        for(int v:ch[u]){dep[v]=dep[u]+1; stk.push_back(v);}
    }
    for(int i=n-1;i>=0;i--){
        int u=order[i]; sz[u]=1;
        for(int v:ch[u]) sz[u]+=sz[v];
    }
    vector<long long> v(n);
    for(int u=1;u<=n;u++) v[u-1]=(long long)(sz[u]-1)-dep[u]-w[u];
    sort(v.begin(),v.end(),greater<long long>());
    long long ans=0;
    for(int i=0;i<n;i+=2) ans+=v[i];
    printf("%lld\n",ans);
    return 0;
}
// Time: O(n log n), Memory: O(n)
