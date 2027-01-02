
#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<long long> c(101,0);
for(int i=0;i<N;i++){int x;scanf("%d",&x);c[x]++;}
long long s=0;for(int i=1;i<=100;i++)if(c[i]>=3)s+=c[i]*(c[i]-1)*(c[i]-2)/6;
printf("%lld\n",s);return 0;}
