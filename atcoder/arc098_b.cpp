#include <bits/stdc++.h>
using namespace std;
int main(){int n;if(scanf("%d",&n)!=1)return 0;vector<long long>a(n);for(auto&x:a)scanf("%lld",&x);
 long long ans=0,s=0,xr=0;int l=0;
 for(int r=0;r<n;r++){s+=a[r];xr^=a[r];
  while((s!=xr)&&l<=r){s-=a[l];xr^=a[l];l++;}
  ans+=(long long)(r-l+1);}
 printf("%lld\n",ans);return 0;}
