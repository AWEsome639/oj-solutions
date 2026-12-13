#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
ll gcd(ll a,ll b){ while(b){ll t=a%b;a=b;b=t;} return a; }
int main(){
  ll n; int m; cin>>n>>m;
  vector<ll> x(m);
  map<ll,int> mp;
  for(int i=0;i<m;i++){cin>>x[i];mp[x[i]]++;}
  vector<ll> val; vector<int> cnt;
  for(auto&kv:mp){val.push_back(kv.first);cnt.push_back(kv.second);}
  int s=val.size();
  int full=1<<s;
  vector<ll> f(full,0);
  for(int mask=0;mask<full;mask++){
    ll l=1;
    for(int j=0;j<s;j++) if(mask>>j&1){
      ll g=gcd(l,val[j]);
      l=l/g*val[j];
      if(l>n){l=n+1;break;}
    }
    f[mask]=(l<=n)? (n/l)%MOD : 0;
  }
  for(int j=0;j<s;j++)
    for(int mask=0;mask<full;mask++) if(!(mask>>j&1))
      f[mask]=(f[mask]-f[mask|(1<<j)]+MOD)%MOD;
  vector<vector<ll>> C(m+1,vector<ll>(m+1,0));
  for(int i=0;i<=m;i++){C[i][0]=1;for(int j=1;j<=i;j++)C[i][j]=(C[i-1][j-1]+C[i-1][j])%MOD;}
  vector<ll> p(m+1,0);
  ll inv2=(MOD+1)/2;
  for(int a=0;a<=m;a++){
    ll t=0;
    for(int q=0;q<=a;q+=4) t=(t+C[a][q])%MOD;
    ll den=1; for(int q=0;q<a;q++) den=den*inv2%MOD;
    p[a]=t*den%MOD;
  }
  ll ans=0;
  for(int mask=0;mask<full;mask++){
    int a=0;
    for(int j=0;j<s;j++) if(mask>>j&1) a+=cnt[j];
    ans=(ans+f[mask]*p[a])%MOD;
  }
  cout<<ans<<"\n";
}
// Time: O(2^s * s + m^2), Memory: O(2^s + m^2)
