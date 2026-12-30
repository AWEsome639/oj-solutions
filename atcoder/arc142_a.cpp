#include <cstdio>
typedef long long ll;
ll rev(ll x){ ll r=0; while(x>0){ r=r*10+x%10; x/=10; } return r; }
ll f(ll x){ ll best=x,v=x; for(int i=0;i<3;i++){ v=rev(v); if(v<best) best=v; } return best; }
int main(){
  ll N,K; scanf("%lld %lld",&N,&K);
  if(K>N){ printf("0\n"); return 0; }
  ll cand[3]={K,0,0};
  cand[1]=rev(cand[0]); cand[2]=rev(cand[1]);
  ll seen[64]; int sc=0; ll cnt=0;
  for(int i=0;i<3;i++){
    ll y=cand[i];
    if(y<=0) continue;
    for(int t=0;;t++){
      if(y>N) break;
      bool dup=false;
      for(int j=0;j<sc;j++) if(seen[j]==y) dup=true;
      if(!dup){ seen[sc++]=y; if(f(y)==K) cnt++; }
      if(y>N/10) break;
      y*=10;
    }
  }
  printf("%lld\n",cnt);
}
