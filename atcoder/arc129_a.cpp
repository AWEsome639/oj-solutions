#include <cstdio>
typedef long long ll;
ll N;
ll cntLE(ll X){
  if(X<0) return 0;
  ll res=0; int rel=0;
  for(int pos=60;pos>=0;pos--){
    int nb=(int)((N>>pos)&1), xb=(int)((X>>pos)&1);
    if(xb==1){
      int nrel=rel;
      if(rel==0){int xo=0^nb; if(xo>nb) nrel=-1; else if(xo<nb) nrel=1;}
      if(nrel==1) res += (1LL<<pos);
      else if(nrel==0){ ll base=0; for(int i=pos-1;i>=0;i--) if((N>>i)&1) base += (1LL<<i); res += base; }
    }
    if(rel==0){int xo=xb^nb; if(xo>nb){rel=-1;} else if(xo<nb) rel=1;}
    if(rel<0) return res;
  }
  if(rel==1) res++;
  return res;
}
int main(){ll L,R;scanf("%lld%lld%lld",&N,&L,&R);printf("%lld\n",cntLE(R)-cntLE(L-1));return 0;}
