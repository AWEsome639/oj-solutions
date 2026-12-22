#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef __int128 lll;
ll gcdll(ll a,ll b){while(b){ll t=a%b;a=b;b=t;}return a;}
int main(){ll N;int K;if(scanf("%lld %d",&N,&K)!=2)return 0;vector<ll> a;for(int i=0;i<K;i++){ll x;scanf("%lld",&x);a.push_back(x);}sort(a.begin(),a.end());a.erase(unique(a.begin(),a.end()),a.end());vector<ll> b;for(ll x:a){bool dom=false;for(ll y:b)if(x%y==0){dom=true;break;}if(!dom)b.push_back(x);}a=b;
 if(N<=2000000LL){vector<char> eaten((size_t)N,0);ll cnt=0;for(ll x:a){if(x==1){cnt=N;break;}for(ll i=0;i<N;i+=x){if(!eaten[(size_t)i]){eaten[(size_t)i]=1;cnt++;}}}printf("%lld\n",N-cnt);return 0;}
 int m=a.size();int lim=1<<m;vector<ll> lc(lim,1);vector<int> bits(lim,0);ll eaten=0;
 for(int mask=1;mask<lim;mask++){int low=__builtin_ctz(mask);int prev=mask&(mask-1);ll l=lc[prev];ll g=gcdll(l,a[low]);lll nl=(lll)(l/g)*a[low];if(nl>N)nl=N;lc[mask]=(ll)nl;bits[mask]=bits[prev]+1;ll cnt=(N-1)/lc[mask]+1;if(bits[mask]&1)eaten+=cnt;else eaten-=cnt;}
 printf("%lld\n",N-eaten);return 0;}
