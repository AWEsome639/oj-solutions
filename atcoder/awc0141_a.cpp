#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n;ll K;ll S,E;scanf("%d %lld %lld %lld",&n,&K,&S,&E);
ll tot=0;for(int i=0;i<n;i++){ll t,h,b;scanf("%lld %lld %lld",&t,&h,&b);
if(t>=S&&t<=E&&h>=K)tot+=b;}
printf("%lld\n",tot);return 0;}
