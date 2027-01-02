#include <cstdio>
#include <iostream>
using namespace std;
typedef long long ll;typedef unsigned long long ull;typedef __int128 lll;
ll mulmod(ll a,ll b,ll m){return (ll)((lll)a*b%m);}
ll powmod(ll a,ll e,ll m){ll r=1%m;a%=m;while(e>0){if(e&1)r=mulmod(r,a,m);a=mulmod(a,a,m);e>>=1;}return r;}
bool isPrime(ll n){if(n<2)return false;
 static int small[]={2,3,5,7,11,13,17,19,23,29,31,37};
 for(int i=0;i<12;i++){if(n==small[i])return true;if(n%small[i]==0)return false;}
 ll d=n-1;int s=0;while(d%2==0){d/=2;s++;}
 for(int i=0;i<12;i++){ll a=small[i];ll x=powmod(a,d,n);if(x==1||x==n-1)continue;bool ok=false;
  for(int r=1;r<s;r++){x=mulmod(x,x,n);if(x==n-1){ok=true;break;}}
  if(!ok)return false;}
 return true;}
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int T;cin>>T;while(T--){ll n;cin>>n;ll m=n;while(!isPrime(m))m++;cout<<(m-n)<<endl;}
 return 0;}
