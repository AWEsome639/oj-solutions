#include <bits/stdc++.h>
using namespace std;
int main(){int n;if(scanf("%d",&n)!=1)return 0;long long prod=1;int neg=0;bool any=false;long long maxNeg=0;
 for(int i=0;i<n;i++){long long x;scanf("%lld",&x);if(x==0)continue;any=true;prod*=x;if(x<0){neg++;if(neg==1||x>maxNeg)maxNeg=x;}}
 long long ans; if(!any) ans=1; else { if(neg%2==1) prod/=maxNeg; ans=prod; }
 printf("%lld\n",ans); return 0;}
