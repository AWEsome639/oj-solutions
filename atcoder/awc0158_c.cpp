#include <bits/stdc++.h>
using namespace std;
int main(){int N,Q; long long V; if(scanf("%d %lld %d",&N,&V,&Q)!=3)return 0;
 vector<long long> T(N+1),W(N+1);
 for(int i=1;i<=N;i++) scanf("%lld %lld",&T[i],&W[i]);
 vector<long long> vel(N+1), posAt(N+1,0);
 for(int i=1;i<=N;i++) vel[i] = W[i]>0 ? W[i]+V : W[i]-V;
 for(int i=2;i<=N;i++) posAt[i]=posAt[i-1]+vel[i-1]*(T[i]-T[i-1]);
 for(int q=0;q<Q;q++){ long long X; scanf("%lld",&X);
  if(X < T[1]){ printf("0\n"); continue; }
  int lo=1,hi=N,ans=1;
  while(lo<=hi){ int mid=(lo+hi)/2; if(T[mid]<=X){ans=mid;lo=mid+1;} else hi=mid-1; }
  printf("%lld\n", posAt[ans]+vel[ans]*(X-T[ans]));
 }
 return 0;}
