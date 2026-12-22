#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int T;if(scanf("%d",&T)!=1)return 0;string out;
 while(T--){int N;ll H;scanf("%d %lld",&N,&H);ll lo=H,hi=H,pt=0;bool ok=true;
   for(int i=0;i<N;i++){ll t,l,u;scanf("%lld %lld %lld",&t,&l,&u);if(!ok)continue;ll dt=t-pt;
     ll nlo=max(l,lo-dt),nhi=min(u,hi+dt);
     if(nlo>nhi)ok=false;else{lo=nlo;hi=nhi;pt=t;}
   }
   out+=ok?"Yes\n":"No\n";
 }
 fputs(out.c_str(),stdout);return 0;}
