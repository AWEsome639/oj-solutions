// HS09SHIP - Starship: probability that a 3D simple random walk (6 directions)
// is at the destination after exactly n seconds.
// Decompose: choose m of n steps to be along z (others along x/y):
//   P = sum_m C(n,m) (1/3)^m (2/3)^(n-m) * Pz(m,dz) * P2(m2,dx,dy)
//   Pz(m,dz) = C(m,(m+dz)/2) / 2^m
//   P2(k,dx,dy) = C(k,(k+dx+dy)/2)*C(k,(k+dx-dy)/2) / 4^k
#include <bits/stdc++.h>
using namespace std;
static double lfac[1005];
static double logbinom(int n,int k){ if(k<0||k>n) return -1e300; return lfac[n]-lfac[k]-lfac[n-k]; }

int main(){
    lfac[0]=0.0; for(int i=1;i<=1004;i++) lfac[i]=lfac[i-1]+log((double)i);
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n; long long sx,sy,sz,tx,ty,tz;
        scanf("%d %lld %lld %lld %lld %lld %lld",&n,&sx,&sy,&sz,&tx,&ty,&tz);
        long long dx=tx-sx, dy=ty-sy, dz=tz-sz;
        long long man=llabs(dx)+llabs(dy)+llabs(dz);
        if(man>n || ((n-man)&1)){ printf("0.0000000000\n"); continue; }
        double L3=log(3.0), L2=log(2.0), L4=log(4.0);
        double best=-1e300, sum=0.0;
        for(int m=(int)llabs(dz); m<=n; m++){
            if(((m-(int)llabs(dz))&1)) continue;
            int k=n-m;
            // 2D part on k steps to (dx,dy)
            long long a=k+dx+dy, b=k+dx-dy;
            if(a<0||b<0||(a&1)||(b&1)) continue;
            double lc2=logbinom(k,(int)(a/2))+logbinom(k,(int)(b/2));
            if(lc2<-1e290) continue;
            double lp = logbinom(n,m) + m*(-L3) + k*(-(L3-L2))   // (1/3)^m (2/3)^k
                      + logbinom(m,(int)((m+dz)/2)) - m*L2
                      + lc2 - k*L4;
            if(lp>best){ sum=sum*exp(best-lp)+1.0; best=lp; }
            else sum+=exp(lp-best);
        }
        double ans = (sum<=0.0)? 0.0 : exp(best)*sum;
        printf("%.10f\n",ans);
    }
    return 0;
}
