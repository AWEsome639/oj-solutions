#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef __int128 i128;
int main(){int N;long long P;if(scanf("%d %lld",&N,&P)!=2)return 0;
 vector<ll> fact(N+1,1%P);for(int i=1;i<=N;i++)fact[i]=(ll)((i128)fact[i-1]*i%P);
 ll ans=0;
 for(int k=2;k<=N;k++){
   ll u=fact[k]%P, v=fact[k]%P;
   for(int t=k;t<N;t++){
     ll nu=(ll)(((i128)u*(t+2)+fact[t])%P);
     ll nv=(ll)(((i128)v*(t+3)+3*(i128)u+fact[t])%P);
     u=nu;v=nv;
   }
   ll term=((i128)(N%P)*u%P - v)%P;if(term<0)term+=P;
   ans+=term;if(ans>=P)ans-=P;
 }
 printf("%lld\n",ans%P);return 0;}
