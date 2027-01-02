#include <bits/stdc++.h>
int main(){int N,K;if(scanf("%d %d",&N,&K)!=2)return 0;long long s=0;
for(int i=0;i<N;i++){long long a;scanf("%lld",&a);s+=a;}
printf((K>=s&&((K-s)%2==0))?"Yes\n":"No\n");return 0;}
