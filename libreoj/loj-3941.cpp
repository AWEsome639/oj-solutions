#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int n; scanf("%d",&n);
    vector<pair<ll,ll>> p(n);
    for(int i=0;i<n;i++){
        ll x,e; scanf("%lld %lld",&x,&e);
        p[i]={e-x, e+x};
    }
    sort(p.begin(),p.end(),[](const pair<ll,ll>&a,const pair<ll,ll>&b){
        if(a.first!=b.first) return a.first>b.first;
        return a.second>b.second;
    });
    int ans=0; ll maxR=-1;
    for(auto& q:p){
        if(q.second>maxR){ ans++; maxR=q.second; }
    }
    printf("%d\n",ans);
    return 0;
}
// Time: O(n log n), Memory: O(n)
