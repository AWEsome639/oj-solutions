#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll sum_f(ll n){ if(n<=0) return 0; ll m=n/2; ll s=2*m*m+m; if(n%2==1) s+=n+1; return s; }
int main(){int T;if(scanf("%d",&T)!=1)return 0;while(T--){ll a,b;scanf("%lld %lld",&a,&b);ll l=min(a,b),r=max(a,b);printf("%lld\n",sum_f(r)-sum_f(l-1));}return 0;}
