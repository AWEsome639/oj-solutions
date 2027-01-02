#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n;ll K;scanf("%d %lld",&n,&K);vector<ll> a(n);
for(int i=0;i<n;i++)scanf("%lld",&a[i]);
int best=1,cur=1;
for(int i=1;i<n;i++){if(llabs(a[i]-a[i-1])<=K)cur++;else cur=1;if(cur>best)best=cur;}
printf("%d\n",best);return 0;}
