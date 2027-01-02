#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n,k;scanf("%d %d",&n,&k);vector<ll> p(n);
for(int i=0;i<n;i++)scanf("%lld",&p[i]);
sort(p.rbegin(),p.rend());ll tot=0;for(int i=0;i<min(n,k);i++)tot+=p[i];
printf("%lld\n",tot);return 0;}
