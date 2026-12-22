#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MOD=998244353, RT=3;
ll pw(ll a,ll b){ll r=1;a%=MOD;while(b){if(b&1)r=r*a%MOD;a=a*a%MOD;b>>=1;}return r;}
void ntt(vector<int>& a,bool inv){
 int n=a.size();
 for(int i=1,j=0;i<n;i++){int bit=n>>1;for(;j&bit;bit>>=1)j^=bit;j^=bit;if(i<j)swap(a[i],a[j]);}
 for(int len=2;len<=n;len<<=1){
  int wl=(int)pw(RT,(MOD-1)/len); if(inv)wl=(int)pw(wl,MOD-2);
  for(int i=0;i<n;i+=len){ll w=1;int half=len>>1;for(int j=0;j<half;j++){int u=a[i+j],v=(int)(a[i+j+half]*w%MOD);int x=u+v;if(x>=MOD)x-=MOD;int y=u-v;if(y<0)y+=MOD;a[i+j]=x;a[i+j+half]=y;w=w*wl%MOD;}}
 }
 if(inv){ll invn=pw(n,MOD-2);for(int i=0;i<n;i++)a[i]=(int)(a[i]*invn%MOD);}
}
int main(){int X1,X2,X3;if(scanf("%d %d %d",&X1,&X2,&X3)!=3)return 0;int G=X2+1;
 int NM=max(max(X1,X3),G)+5;vector<ll> fact(NM+1),invf(NM+1);fact[0]=1;for(int i=1;i<=NM;i++)fact[i]=fact[i-1]*i%MOD;invf[NM]=pw(fact[NM],MOD-2);for(int i=NM;i>=1;i--)invf[i-1]=invf[i]*i%MOD;
 auto C=[&](int n,int r)->ll{ if(r<0||r>n)return 0; return fact[n]*invf[r]%MOD*invf[n-r]%MOD; };
 int lim1=min(X1,G),lim3=min(X3,G);
 int need=lim1+lim3+1;int nttn=1;while(nttn<need)nttn<<=1;
 vector<int> a(nttn,0),b(nttn,0);
 for(int i=1;i<=lim1;i++)a[i]=(int)(C(X1-1,i-1)*invf[i]%MOD);
 for(int j=1;j<=lim3;j++)b[j]=(int)(C(X3-1,j-1)*invf[j]%MOD);
 ntt(a,false);ntt(b,false);for(int i=0;i<nttn;i++)a[i]=(int)((ll)a[i]*b[i]%MOD);ntt(a,true);
 ll ans=0;int limk=min(G,lim1+lim3);for(int k=2;k<=limk;k++)ans=(ans+(ll)a[k]*invf[G-k])%MOD;ans=ans*fact[G]%MOD;
 printf("%lld\n",ans);return 0;}
