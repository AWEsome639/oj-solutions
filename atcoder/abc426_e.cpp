#include <bits/stdc++.h>
using namespace std;
typedef long double ld;
int main(){int T;if(scanf("%d",&T)!=1)return 0;
 while(T--){long long v[8];for(int i=0;i<8;i++)scanf("%lld",&v[i]);
  ld TSx=v[0],TSy=v[1],TGx=v[2],TGy=v[3],ASx=v[4],ASy=v[5],AGx=v[6],AGy=v[7];
  ld dTx=TGx-TSx,dTy=TGy-TSy; ld Td=sqrtl(dTx*dTx+dTy*dTy); ld uTx=dTx/Td,uTy=dTy/Td;
  ld dAx=AGx-ASx,dAy=AGy-ASy; ld Ad=sqrtl(dAx*dAx+dAy*dAy); ld uAx=dAx/Ad,uAy=dAy/Ad;
  ld t1=min(Td,Ad),t2=max(Td,Ad);
  ld ans=hypotl(TSx-ASx,TSy-ASy);
  auto posT=[&](ld t,ld&x,ld&y){ if(t<Td-1e-12L){x=TSx+t*uTx;y=TSy+t*uTy;}else{x=TGx;y=TGy;} };
  auto posA=[&](ld t,ld&x,ld&y){ if(t<Ad-1e-12L){x=ASx+t*uAx;y=ASy+t*uAy;}else{x=AGx;y=AGy;} };
  auto consider=[&](ld lo,ld hi){ ld tx,ty,ax,ay;posT(lo,tx,ty);posA(lo,ax,ay); ld px=tx-ax,py=ty-ay;
    ld vtx,vty,vax,vay; if(lo<Td-1e-12L){vtx=uTx;vty=uTy;}else{vtx=0;vty=0;} if(lo<Ad-1e-12L){vax=uAx;vay=uAy;}else{vax=0;vay=0;}
    ld vx=vtx-vax,vy=vty-vay; ld s=hi-lo; ld sstar=0; ld vv=vx*vx+vy*vy; if(vv>1e-30L){ sstar=-(px*vx+py*vy)/vv; if(sstar<0)sstar=0; if(sstar>s)sstar=s; }
    ld qx=px+sstar*vx,qy=py+sstar*vy; ld d=sqrtl(qx*qx+qy*qy); if(d<ans)ans=d; };
  consider(0,t1); consider(t1,t2);
  { ld d=hypotl(TGx-AGx,TGy-AGy); if(d<ans)ans=d; }
  printf("%.15Lf\n",ans);
 } return 0;}
