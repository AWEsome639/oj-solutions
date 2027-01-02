#include <bits/stdc++.h>
using namespace std;
int main(){long long n,k;scanf("%lld %lld",&n,&k);vector<long long>a(n);
for(auto&v:a)scanf("%lld",&v);
long long lo=0,hi=1000000000LL;
while(lo<hi){long long mid=(lo+hi)/2;long long c=0;
for(auto&v:a){c+=mid/v;if(c>=k)break;}
if(c>=k)hi=mid;else lo=mid+1;}
printf("%lld\n",lo);}
