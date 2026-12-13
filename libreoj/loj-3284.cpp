#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
  ios::sync_with_stdio(false); cin.tie(nullptr);
  int n; ll M; cin>>n>>M;
  ll PHI=M-1;
  vector<int> comp(n+1,0);
  ll fact=1;
  for(int i=1;i<=n;i++) fact=fact*i%PHI;
  auto powmod=[&](ll a,ll b)->ll{
    ll r=1; a%=M;
    while(b){ if(b&1) r=r*a%M; a=a*a%M; b>>=1; }
    return r;
  };
  ll ans=1;
  for(int p=2;p<=n;p++){
    if(comp[p]) continue;
    for(int z=p;z<=n;){
      ll without=1;
      for(int i=1;i<=n;i++){
        if(i%z==0) without=without*(i-1)%PHI;
        else without=without*i%PHI;
      }
      ll with=(fact-without+PHI)%PHI;
      ans=ans*powmod(p,with)%M;
      if(z>n/p) break;
      z*=p;
    }
    for(int j=2*p;j<=n;j+=p) comp[j]=1;
  }
  cout<<ans<<"\n";
}
// Time: O(n^2 / log n), Memory: O(n)
