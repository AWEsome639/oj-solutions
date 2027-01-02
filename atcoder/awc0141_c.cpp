#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll NEG=-1e18;
int main(){int n,m;scanf("%d %d",&n,&m);
vector<vector<ll>> g(n,vector<ll>(m));
for(int i=0;i<n;i++)for(int j=0;j<m;j++)scanf("%lld",&g[i][j]);
vector<ll> d0(m),d1(m),d2(m);
for(int j=0;j<m;j++)d0[j]=d1[j]=d2[j]=g[0][j];
for(int i=1;i<n;i++){
vector<ll> e0(m,NEG),e1(m,NEG),e2(m,NEG);
for(int j=0;j<m;j++){
ll best=max(d0[j],max(d1[j],d2[j]));
if(best>NEG/2)e0[j]=best+g[i][j];
if(j-1>=0){ll b=max(d0[j-1],d2[j-1]);if(b>NEG/2)e1[j]=b+g[i][j];}
if(j+1<m){ll b=max(d0[j+1],d1[j+1]);if(b>NEG/2)e2[j]=b+g[i][j];}
}
d0=e0;d1=e1;d2=e2;
}
ll ans=NEG;for(int j=0;j<m;j++)ans=max(ans,max(d0[j],max(d1[j],d2[j])));
printf("%lld\n",ans);return 0;}
