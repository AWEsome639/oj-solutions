#include <cstdio>
typedef long long ll;
static const ll P=10567201LL;
ll pw(ll b,ll e,ll m){ ll r=1%m; b%=m; while(e>0){ if(e&1) r=r*b%m; b=b*b%m; e>>=1; } return r; }
ll fact[1005], invfact[1005];
ll Cbin(ll a,int m){
  if(m<0) return 0;
  ll r=1;
  for(int i=0;i<m;i++){ ll t=((a-i)%P+P)%P; r=r*t%P; }
  return r*invfact[m]%P;
}
int main(){
  fact[0]=1; for(int i=1;i<=1000;i++) fact[i]=fact[i-1]*(ll)i%P;
  invfact[1000]=pw(fact[1000],P-2,P);
  for(int i=1000;i--;){ invfact[i]=invfact[i+1]*(ll)(i+1)%P; }
  int n,m,v;
  while(scanf("%d %d %d",&n,&m,&v)==3){
    if(n==0&&m==0&&v==0) break;
    ll Q=pw(2,n,P);
    ll H=pw(2,n-1,P);
    ll cm=Cbin(Q,m);
    ll e=0;
    for(int j=0;j<=m;j++){
      ll t=Cbin(H,j)*Cbin(H,m-j)%P;
      if((m-j)&1) e=(e-t+P)%P; else e=(e+t)%P;
    }
    ll num;
    if(v==0) num=(cm%P + ((Q-1)%P+P)%P*e)%P;
    else num=(cm%P - e%P + P)%P;
    ll ans=num%P*pw(Q,P-2,P)%P;
    printf("%lld\n",ans%P);
  }
  return 0;
}
