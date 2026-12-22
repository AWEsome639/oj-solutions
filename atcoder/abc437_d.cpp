#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef __int128 lll;
const ll MOD=998244353;
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;vector<ll>A(N),B(M);for(int i=0;i<N;i++)scanf("%lld",&A[i]);for(int j=0;j<M;j++)scanf("%lld",&B[j]);
 sort(B.begin(),B.end());vector<ll> pre(M+1,0);for(int j=0;j<M;j++)pre[j+1]=pre[j]+B[j];
 lll ans=0;for(int i=0;i<N;i++){ll a=A[i];int k=upper_bound(B.begin(),B.end(),a)-B.begin();
   lll left=(lll)k*a-pre[k]; lll right=(lll)(pre[M]-pre[k])-(lll)(M-k)*a; ans+=left+right;}
 ll res=(ll)(ans%MOD);if(res<0)res+=MOD;printf("%lld\n",res);return 0;}
