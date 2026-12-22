#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int T;if(scanf("%d",&T)!=1)return 0;while(T--){ll n;scanf("%lld",&n);ll m=4*n;ll total=m*(m-1)*(m-2)/6;ll deg=(n>=3)?4*(n*(n-1)*(n-2)/6):0;printf("%lld\n",total-deg);}return 0;}
