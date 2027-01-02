#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,Q; if(!(cin>>N>>Q)) return 0;
 vector<long long> H(N+1);
 for(int i=1;i<=N;i++) cin>>H[i];
 for(int q=0;q<Q;q++){
   int type; cin>>type;
   if(type==1){ int x; long long h; cin>>x>>h; H[x]=h; }
   else{
     int a,b; cin>>a>>b;
     long long bestNum=-1,bestDen=1; int bestIdx=-1;
     for(int p=a;p<=b;p++){
       long long ln=0, ld=1;
       for(int l=1;l<p;l++){
         long long cn=H[l], cd=p-l;
         if((__int128)cn*ld > (__int128)ln*cd){ ln=cn; ld=cd; }
       }
       long long rn=0, rd=1;
       for(int r=p+1;r<=N;r++){
         long long cn=H[r], cd=r-p;
         if((__int128)cn*rd > (__int128)rn*cd){ rn=cn; rd=cd; }
       }
       long long num = ld*rd;
       long long den = ld*rd + ln*rd + rn*ld;
       if(bestIdx<0 || (__int128)num*bestDen > (__int128)bestNum*den){
         bestNum=num; bestDen=den; bestIdx=p;
       }
     }
     cout<<bestIdx<<"\n";
   }
 }
 return 0;}
