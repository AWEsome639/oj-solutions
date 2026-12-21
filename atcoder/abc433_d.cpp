#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int len(ll x){int l=0;do{l++;x/=10;}while(x);return l;}
int main(){int N;ll M;if(scanf("%d %lld",&N,&M)!=2)return 0;vector<ll>A(N);for(int i=0;i<N;i++)scanf("%lld",&A[i]);
 vector<vector<ll>> bylen(11);for(int i=0;i<N;i++)bylen[len(A[i])].push_back(A[i]%M);
 ll ans=0;
 for(int d=1;d<=10;d++){if(bylen[d].empty())continue;ll p=1;for(int k=0;k<d;k++)p=p*10%M;
   vector<ll> v(N);for(int i=0;i<N;i++)v[i]=(ll)((__int128)(A[i]%M)*p%M);sort(v.begin(),v.end());
   for(ll a:bylen[d]){ll need=(M-(a%M))%M;ans+=(ll)(upper_bound(v.begin(),v.end(),need)-lower_bound(v.begin(),v.end(),need));}
 }
 printf("%lld\n",ans);return 0;}
