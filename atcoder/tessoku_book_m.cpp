#include <bits/stdc++.h>
using namespace std;
int main(){int n;long long k;scanf("%d %lld",&n,&k);vector<long long>a(n);
for(auto&v:a)scanf("%lld",&v);
long long ans=0;int j=0;
for(int i=0;i<n;i++){if(j<i)j=i;while(j+1<n&&a[j+1]-a[i]<=k)j++;ans+=(j-i);}
printf("%lld\n",ans);}
