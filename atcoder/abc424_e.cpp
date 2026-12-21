#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int T;scanf("%d",&T);while(T--){int N;ll K,X;scanf("%d %lld %lld",&N,&K,&X);vector<ll>A(N);for(int i=0;i<N;i++)scanf("%lld",&A[i]);
 auto check=[&](double L)->bool{ ll R=0; __int128 NL=0,N2L=0; double L2=2.0*L;
   for(int i=0;i<N;i++){ double a=(double)A[i]; if(a>=L){ R++;
       // D = floor(log2(a/L))
       int D=(int)floor(log2(a/L));
       // clamp adjustment
       while(D>0 && (double)A[i]/ldexp(1.0,D) < L) D--;
       while(D<62 && (double)A[i]/ldexp(1.0,D+1) >= L) D++;
       __int128 cnt=((__int128)1<<(D+1))-1; NL+=cnt; if(NL> (__int128)K+5) NL=(__int128)K+5;
       if(a>=L2){ int D2=(int)floor(log2(a/L2));
         while(D2>0 && (double)A[i]/ldexp(1.0,D2) < L2) D2--;
         while(D2<62 && (double)A[i]/ldexp(1.0,D2+1) >= L2) D2++;
         __int128 c2=((__int128)1<<(D2+1))-1; N2L+=c2; if(N2L>(__int128)K+5) N2L=(__int128)K+5; }
     } }
   if(NL <= (__int128)K) return false; // F=0 < X (X>=1)
   __int128 mn = N2L < (__int128)K ? N2L : (__int128)K;
   __int128 F = (__int128)R + 2*mn - K;
   return F >= X;
 };
 double lo=0, hi=1e9+1;
 for(int it=0; it<90; it++){ double mid=(lo+hi)/2; if(check(mid)) lo=mid; else hi=mid; }
 printf("%.12f\n", lo);
 } return 0;}
