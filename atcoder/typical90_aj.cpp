#include <bits/stdc++.h>
using namespace std;
int main(){int N;scanf("%d",&N);int Q0;scanf("%d",&Q0);
 long long mx[4]={LLONG_MIN,LLONG_MIN,LLONG_MIN,LLONG_MIN},mn[4]={LLONG_MAX,LLONG_MAX,LLONG_MAX,LLONG_MAX};
 vector<array<long long,4>> v(N+1);
 for(int i=1;i<=N;i++){long long x,y;scanf("%lld %lld",&x,&y);
  v[i]={x+y,x-y,-x+y,-x-y};
  for(int k=0;k<4;k++){mx[k]=max(mx[k],v[i][k]);mn[k]=min(mn[k],v[i][k]);}}
 int Q=Q0;
 while(Q--){int q;scanf("%d",&q);long long ans=0;
  for(int k=0;k<4;k++){ans=max(ans,llabs(v[q][k]-mx[k]));ans=max(ans,llabs(v[q][k]-mn[k]));}
  printf("%lld\n",ans);}
 return 0;}
