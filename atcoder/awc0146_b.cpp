#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int h,w;scanf("%d %d",&h,&w);
vector<vector<ll>> g(h,vector<ll>(w));
for(int i=0;i<h;i++)for(int j=0;j<w;j++)scanf("%lld",&g[i][j]);
vector<ll> rs(h,0),cs(w,0);
for(int i=0;i<h;i++)for(int j=0;j<w;j++){rs[i]+=g[i][j];cs[j]+=g[i][j];}
ll best=LLONG_MIN;
for(int i=0;i<h;i++)for(int j=0;j<w;j++){ll v=rs[i]+cs[j]-g[i][j];if(v>best)best=v;}
printf("%lld\n",best);return 0;}
