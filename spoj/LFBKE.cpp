#include <bits/stdc++.h>
using namespace std;
int main(){int t;if(scanf("%d",&t)!=1)return 0;while(t--){long long p,y,r1,r2;scanf("%lld %lld %lld %lld",&p,&y,&r1,&r2);long double simple=(long double)p*r1*y/100.0L;long double comp=(long double)p*(powl(1.0L+(long double)r2/100.0L,(long double)y)-1.0L);long double diff=simple-comp;long double tol=1e-9L*max(1.0L,fabsl(simple));if(fabsl(diff)<=tol)puts("Confused huh!");else if(diff<0)puts("Bank 1");else puts("Bank 2");}return 0;}
