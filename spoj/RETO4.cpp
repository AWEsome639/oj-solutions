#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n;ll a;if(scanf("%d %lld",&n,&a)!=2)return 0;vector<ll> x(n);for(int i=0;i<n;i++)scanf("%lld",&x[i]);if(n==1){puts("0");return 0;}sort(x.begin(),x.end());
 ll c1=(x[n-2]-x[0])+min(llabs(a-x[0]),llabs(a-x[n-2]));
 ll c2=(x[n-1]-x[1])+min(llabs(a-x[1]),llabs(a-x[n-1]));
 printf("%lld\n",min(c1,c2));return 0;}
