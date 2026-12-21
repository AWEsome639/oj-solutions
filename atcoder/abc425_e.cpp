#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef __int128 lll;
ll exgcd(ll a,ll b,ll&x,ll&y){ if(!b){x=1;y=0;return a;} ll x1,y1; ll g=exgcd(b,a%b,x1,y1); x=y1; y=x1-(a/b)*y1; return g; }
ll modinv(ll a,ll m){ ll x,y; exgcd(a,m,x,y); x%=m; if(x<0)x+=m; return x; }
int main(){int T;ll M;if(scanf("%d %lld",&T,&M)!=2)return 0;
 vector<pair<ll,int>> fac; ll mm=M; for(ll p=2;p*p<=mm;p++){ if(mm%p==0){int e=0;while(mm%p==0){mm/=p;e++;}fac.push_back(make_pair(p,e));} } if(mm>1)fac.push_back(make_pair(mm,1));
 int K=fac.size(); vector<ll> mod(K), coef(K);
 for(int k=0;k<K;k++){ ll q=1; for(int e=0;e<fac[k].second;e++) q*=fac[k].first; mod[k]=q; }
 const int MAX=5000;
 vector<vector<ll>> Uf(K,vector<ll>(MAX+1,1)), invUf(K,vector<ll>(MAX+1,1)); vector<vector<int>> Vf(K,vector<int>(MAX+1,0));
 for(int k=0;k<K;k++){ ll p=fac[k].first,q=mod[k];
   for(int j=1;j<=MAX;j++){ int v=0; ll t=j; while(t%p==0){t/=p;v++;} Uf[k][j]=Uf[k][j-1]*(t%q)%q; Vf[k][j]=Vf[k][j-1]+v; }
   for(int j=0;j<=MAX;j++) invUf[k][j]=modinv(Uf[k][j]%q,q);
 }
 for(int k=0;k<K;k++){ ll q=mod[k]; ll Mi=M/q; coef[k]=(ll)((lll)Mi*modinv(Mi%q,q)%M); }
 string out; out.reserve(T*12);
 for(int tc=0;tc<T;tc++){int N;scanf("%d",&N);vector<int>C(N);int S=0;for(int i=0;i<N;i++){scanf("%d",&C[i]);S+=C[i];}
   ll ans=0;
   for(int k=0;k<K;k++){ ll p=fac[k].first; int e=fac[k].second; ll q=mod[k];
     int val=Vf[k][S]; ll unit=Uf[k][S];
     for(int i=0;i<N;i++){ val-=Vf[k][C[i]]; unit=unit*invUf[k][C[i]]%q; }
     ll res;
     if(val>=e) res=0; else { ll pw=1; for(int t=0;t<val;t++) pw*=p; res=unit*(pw%q)%q; }
     ans=(ans+(ll)((lll)(res%M)*coef[k]%M))%M;
   }
   out+=to_string(ans%M); out+='\n';
 }
 fputs(out.c_str(),stdout); return 0;}
