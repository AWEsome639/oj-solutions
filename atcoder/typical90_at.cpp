#include <bits/stdc++.h>
using namespace std;
long long ca[46],cb[46],cc[46];
int main(){int N;if(scanf("%d",&N)!=1)return 0;
 for(int i=0;i<N;i++){long long v;scanf("%lld",&v);ca[v%46]++;}
 for(int i=0;i<N;i++){long long v;scanf("%lld",&v);cb[v%46]++;}
 for(int i=0;i<N;i++){long long v;scanf("%lld",&v);cc[v%46]++;}
 long long ans=0;
 for(int i=0;i<46;i++)for(int j=0;j<46;j++)for(int k=0;k<46;k++)
  if((i+j+k)%46==0)ans+=ca[i]*cb[j]*cc[k];
 printf("%lld\n",ans);return 0;}
