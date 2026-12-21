#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){ll Rt,Ct,Ra,Ca,N;int M,L;if(scanf("%lld %lld %lld %lld %lld %d %d",&Rt,&Ct,&Ra,&Ca,&N,&M,&L)!=7)return 0;
 vector<char> sc(M);vector<ll> sa(M);vector<char> tc(L);vector<ll> ta(L);
 for(int i=0;i<M;i++){char ch[4];scanf("%s %lld",ch,&sa[i]);sc[i]=ch[0];}
 for(int i=0;i<L;i++){char ch[4];scanf("%s %lld",ch,&ta[i]);tc[i]=ch[0];}
 auto dir=[&](char c)->pair<ll,ll>{if(c=='U')return make_pair(-1,0LL);if(c=='D')return make_pair(1,0LL);if(c=='L')return make_pair(0LL,-1LL);return make_pair(0LL,1LL);};
 ll dr=Rt-Ra, dc=Ct-Ca; int i=0,j=0; ll remS=sa[0],remT=ta[0]; ll ans=0;
 while(i<M&&j<L){ ll len=min(remS,remT);
   auto dS=dir(sc[i]), dT=dir(tc[j]); ll vr=dS.first-dT.first, vc=dS.second-dT.second;
   if(vr==0&&vc==0){ if(dr==0&&dc==0) ans+=len; }
   else { bool ok=true; bool has=false; ll k=0;
     if(vr==0){ if(dr!=0) ok=false; } else { if((-dr)%vr!=0) ok=false; else { k=(-dr)/vr; has=true; } }
     if(ok){ if(vc==0){ if(dc!=0) ok=false; } else { if((-dc)%vc!=0) ok=false; else { ll k2=(-dc)/vc; if(!has){ k=k2; has=true; } else if(k!=k2) ok=false; } } }
     if(ok&&has&&k>=1&&k<=len) ans++;
   }
   dr+=len*vr; dc+=len*vc; remS-=len; remT-=len;
   if(remS==0){ i++; if(i<M) remS=sa[i]; }
   if(remT==0){ j++; if(j<L) remT=ta[j]; }
 }
 printf("%lld\n",ans); return 0;}
