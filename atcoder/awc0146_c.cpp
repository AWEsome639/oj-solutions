#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n,m;ll K;scanf("%d %d %lld",&n,&m,&K);
vector<ll> L(n+2,0);for(int i=1;i<=n;i++)scanf("%lld",&L[i]);
vector<ll> d(n+3,0);
for(int j=0;j<m;j++){int x,y;ll z;scanf("%d %d %lld",&x,&y,&z);d[x]+=z;d[y+1]-=z;}
ll cur=0;int cnt=0;
for(int i=1;i<=n;i++){cur+=d[i];if(L[i]+cur>=K)cnt++;}
printf("%d\n",cnt);return 0;}
