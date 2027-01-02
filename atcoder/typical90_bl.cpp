#include <bits/stdc++.h>
using namespace std;
int main(){int N,Q;if(scanf("%d %d",&N,&Q)!=2)return 0;
 vector<long long>a(N);for(int i=0;i<N;i++)scanf("%lld",&a[i]);
 vector<long long>d(N>1?N-1:1);long long tot=0;
 for(int i=0;i+1<N;i++){d[i]=a[i+1]-a[i];tot+=llabs(d[i]);}
 for(int q=0;q<Q;q++){int L,R;long long V;scanf("%d %d %lld",&L,&R,&V);
  if(L>=2){int i=L-2;tot-=llabs(d[i]);d[i]+=V;tot+=llabs(d[i]);}
  if(R<=N-1){int i=R-1;tot-=llabs(d[i]);d[i]-=V;tot+=llabs(d[i]);}
  printf("%lld\n",tot);}
 return 0;}
