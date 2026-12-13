#include <bits/stdc++.h>
using namespace std;
int main(){
  int d,K; cin>>d>>K;
  vector<long long> r(d),p(d);
  for(int i=0;i<d;i++) cin>>r[i]>>p[i];
  vector<long long> S(d+1), SR(d+1), SR2(d+1);
  for(int i=0;i<d;i++){
    S[i+1]=S[i]+p[i];
    SR[i+1]=SR[i]+p[i]*r[i];
    SR2[i+1]=SR2[i]+p[i]*r[i]*r[i];
  }
  auto cost=[&](int l,int q)->long long{
    long long cnt=S[q+1]-S[l], sr=SR[q+1]-SR[l], s2=SR2[q+1]-SR2[l];
    long long v0=sr/cnt;
    long long best=LLONG_MAX;
    for(long long v=v0;v<=v0+1;v++){
      long long e=s2-2*v*sr+v*v*cnt;
      best=min(best,e);
    }
    return best;
  };
  const long long INF=LLONG_MAX;
  vector<long long> dp(d+1,INF); dp[0]=0;
  for(int g=1;g<=K;g++){
    vector<long long> ndp(d+1,INF);
    for(int i=g;i<=d;i++){
      for(int j=g-1;j<i;j++){
        if(dp[j]<INF) ndp[i]=min(ndp[i],dp[j]+cost(j,i-1));
      }
    }
    dp=ndp;
  }
  cout<<dp[d]<<"\n";
}
// Time: O(K d^2), Memory: O(d)
