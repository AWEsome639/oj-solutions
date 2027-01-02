#include <bits/stdc++.h>
using namespace std;
int main(){int N,Q;if(scanf("%d %d",&N,&Q)!=2)return 0;
 vector<long long>a(N);for(int i=0;i<N;i++)scanf("%lld",&a[i]);
 int off=0;
 for(int q=0;q<Q;q++){int t,x,y;scanf("%d %d %d",&t,&x,&y);
  if(t==1){int px=((x-1+off)%N+N)%N, py=((y-1+off)%N+N)%N;swap(a[px],a[py]);}
  else if(t==2){off=(off-1%N+N)%N;}
  else{int px=((x-1+off)%N+N)%N;printf("%lld\n",a[px]);}
 }
 return 0;}
