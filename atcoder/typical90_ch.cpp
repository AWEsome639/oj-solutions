#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007;
int main(){int N,Q;scanf("%d %d",&N,&Q);
 vector<array<int,3>> cond(Q);vector<unsigned long long> W(Q);
 for(int i=0;i<Q;i++){int x,y,z;unsigned long long w;scanf("%d %d %d %llu",&x,&y,&z,&w);cond[i]={x-1,y-1,z-1};W[i]=w;}
 long long ans=1;
 for(int b=0;b<60;b++){
   long long cnt=0;
   for(int mask=0;mask<(1<<N);mask++){
     bool ok=true;
     for(int i=0;i<Q;i++){
       int wb=(int)((W[i]>>b)&1ULL);
       int o=((mask>>cond[i][0])&1)|((mask>>cond[i][1])&1)|((mask>>cond[i][2])&1);
       if(o!=wb){ok=false;break;}
     }
     if(ok)cnt++;
   }
   ans=ans*(cnt%MOD)%MOD;
   if(ans==0)break;
 }
 printf("%lld\n",ans);return 0;}
