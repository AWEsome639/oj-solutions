#include <bits/stdc++.h>
using namespace std;
int main(){
 int N; long long X; scanf("%d %lld",&N,&X);
 vector<long long> U(N),D(N);
 long long sum=0, hi=LLONG_MAX;
 for(int i=0;i<N;i++){scanf("%lld %lld",&U[i],&D[i]); sum+=U[i]+D[i]; hi=min(hi,U[i]+D[i]);}
 auto ok=[&](long long H)->bool{
   long long L=max(0LL,H-D[0]), R=U[0];
   if(L>R) return false;
   for(int i=1;i<N;i++){
     long long lo=max(0LL,H-D[i]), hi2=U[i];
     long long nL=max(lo, L-X), nR=min(hi2, R+X);
     if(nL>nR) return false;
     L=nL; R=nR;
   }
   return true;
 };
 long long lo=0, ans=0;
 while(lo<=hi){ long long mid=(lo+hi)/2; if(ok(mid)){ans=mid; lo=mid+1;} else hi=mid-1; }
 printf("%lld\n", sum - (long long)N*ans);
 return 0;
}
