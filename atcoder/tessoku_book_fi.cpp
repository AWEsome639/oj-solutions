#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
  int N; long long K;
  if(scanf("%d %lld",&N,&K)!=2) return 0;
  vector<long long> A(N);
  for(int i=0;i<N;i++) scanf("%lld",&A[i]);
  long double lo=1.0L, hi=1e9L+10.0L;
  for(int it=0;it<140;it++){
    long double mid=(lo+hi)/2.0L;
    long long s=0;
    for(int i=0;i<N;i++){ s+=(long long)((long double)A[i]/mid); }
    if(s>=K) lo=mid; else hi=mid;
  }
  vector<long long> r(N);
  ll sum=0;
  for(int i=0;i<N;i++){ r[i]=(long long)((long double)A[i]/lo); sum+=r[i]; }
  // correct rounding if sum exceeds K
  while(sum>K){
    int bi=-1; long double bd=-1;
    for(int i=0;i<N;i++){
      if(r[i]<=0) continue;
      long double q=(long double)A[i]/(long double)r[i];
      if(bd<0||q<bd){ bd=q; bi=i; }
    }
    if(bi<0) break;
    r[bi]--; sum--;
  }
  for(int i=0;i<N;i++) printf(i?" %lld":"%lld",r[i]);
  printf("\n");
  return 0;
}
