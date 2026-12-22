#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef __int128 i128;
const i128 INF=((i128)1<<120);
i128 best;
i128 gx,gy;
ll A_,B_;
void eval_even(){
 if(gx%2!=gy%2)return;
 ll cands[6]={0,1,(ll)gx,(ll)gy,(ll)gx-2,(ll)gy-2};
 for(int i=0;i<6;i++){ll h=cands[i];if(h<0||(h%2+2)%2!=(ll)(gx%2))continue;
   ll rem=(ll)gx-h, rem2=(ll)gy-h;
   if(rem>0&&rem%2)continue; if(rem2>0&&rem2%2)continue;
   i128 c1=rem>0?(rem+1)/2:0; i128 c2=rem2>0?(rem2+1)/2:0;
   i128 cost=(i128)2*A_*h+(i128)(A_+B_)*(c1+c2);
   if(cost<best)best=cost;
 }
}
void eval_odd(){
 if(gx%2==gy%2)return;
 ll base[8]={0,1,(ll)gx,(ll)gx-1,(ll)gy,(ll)gy-1,(ll)gx-2,(ll)gy-2};
 for(int pass=0;pass<2;pass++){
   ll target = pass==0 ? ((ll)gx-1) : ((ll)gy-1);
   for(int i=0;i<8;i++){ll h=base[i];if(h<0||((h%2+2)%2)!=((target%2+2)%2))continue;
     ll rem = pass==0 ? (ll)gx-1-h : (ll)gx-h;
     ll rem2= pass==0 ? (ll)gy-h : (ll)gy-1-h;
     if(rem>0&&rem%2)continue; if(rem2>0&&rem2%2)continue;
     i128 c1=rem>0?(rem+1)/2:0; i128 c2=rem2>0?(rem2+1)/2:0;
     i128 cost=(i128)(pass==0?A_:B_)+(i128)2*A_*h+(i128)(A_+B_)*(c1+c2);
     if(cost<best)best=cost;
   }
 }
}
int main(){int TT;if(scanf("%d",&TT)!=1)return 0;string out;
 while(TT--){ll A,B,X,Y;scanf("%lld %lld %lld %lld",&A,&B,&X,&Y);
   ll xx=llabs(X), yy=llabs(Y);
   if(A<=B){A_=A;B_=B;gx=xx;gy=yy;}else{A_=B;B_=A;gx=yy;gy=xx;}
   best=INF;eval_even();eval_odd();
   ll res=(ll)best;out+=to_string(res);out+='\n';
 }
 fputs(out.c_str(),stdout);return 0;}
