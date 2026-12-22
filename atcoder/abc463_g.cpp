#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MOD=998244353;
ll pw(ll a,ll b){ll r=1;a%=MOD;while(b){if(b&1)r=r*a%MOD;a=a*a%MOD;b>>=1;}return r;}
struct Q{int n,m,idx;};
int main(){int T;if(scanf("%d",&T)!=1)return 0;
 int maxN=0;vector<pair<int,ll>> qs(T);
 for(int i=0;i<T;i++){int N;ll X;scanf("%d %lld",&N,&X);qs[i]=make_pair(N,X);if(N>maxN)maxN=N;}
 vector<ll> fact(maxN+1),invf(maxN+1),pw2(maxN+1),invpw2(maxN+1);
 fact[0]=1;for(int i=1;i<=maxN;i++)fact[i]=fact[i-1]*i%MOD;
 invf[maxN]=pw(fact[maxN],MOD-2);for(int i=maxN;i>=1;i--)invf[i-1]=invf[i]*i%MOD;
 pw2[0]=1;ll inv2=(MOD+1)/2;for(int i=1;i<=maxN;i++)pw2[i]=pw2[i-1]*2%MOD;
 invpw2[0]=1;for(int i=1;i<=maxN;i++)invpw2[i]=invpw2[i-1]*inv2%MOD;
 vector<ll> ans(T,0);vector<Q> qq;
 for(int i=0;i<T;i++){int N=qs[i].first;ll X=llabs(qs[i].second);
   if(X>=N){ans[i]=X%MOD;continue;}
   int m=(int)((N+X)/2);
   // if (N+X) odd? floor handled by integer division
   qq.push_back(Q{N,m,i});
 }
 auto C=[&](int n,int m)->ll{if(m<0||m>n||n<0)return 0;return fact[n]*invf[m]%MOD*invf[n-m]%MOD;};
 int B=max(1,(int)(maxN/sqrt((double)max(1,(int)qq.size()))));
 if(B<1)B=1;
 sort(qq.begin(),qq.end(),[&](const Q&a,const Q&b){int ba=a.n/B,bb=b.n/B;if(ba!=bb)return ba<bb;if(ba&1)return a.m>b.m;return a.m<b.m;});
 int cn=0,cm=0;ll P=1; // P(0,0)=1
 for(size_t k=0;k<qq.size();k++){int n=qq[k].n,m=qq[k].m;
   while(cn<n){ // P(cn+1,cm)=2P - C(cn,cm)
     P=(2*P-C(cn,cm))%MOD;if(P<0)P+=MOD;cn++;
   }
   while(cn>n){ // P(cn-1,cm)=(P+C(cn-1,cm))/2
     P=(P+C(cn-1,cm))%MOD*inv2%MOD;cn--;
   }
   while(cm<m){ cm++; P+=C(cn,cm);if(P>=MOD)P-=MOD; }
   while(cm>m){ P-=C(cn,cm);if(P<0)P+=MOD; cm--; }
   int N=qs[qq[k].idx].first;ll X=llabs(qs[qq[k].idx].second);
   ll F=((ll)2*N%MOD)*C(N-1,m)%MOD;
   F=(F+(ll)2*(X%MOD)%MOD*P)%MOD;
   F=(F-(X%MOD)*pw2[N])%MOD;if(F<0)F+=MOD;
   ans[qq[k].idx]=F*invpw2[N]%MOD;
 }
 string out;out.reserve((size_t)T*12);for(int i=0;i<T;i++){out+=to_string(ans[i]);out+='\n';}
 fputs(out.c_str(),stdout);return 0;}
