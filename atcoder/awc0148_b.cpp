#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n;scanf("%d",&n);vector<ll> xs(n),ys(n);
map<ll,int> mx,my;
for(int i=0;i<n;i++){scanf("%lld %lld",&xs[i],&ys[i]);mx[xs[i]]++;my[ys[i]]++;}
ll cx=mx.size(),cy=my.size();
for(int i=0;i<n;i++){
ll a=cx-(mx[xs[i]]==1?1:0), b=cy-(my[ys[i]]==1?1:0);
printf("%lld\n",a*b-(n-1));}
return 0;}
