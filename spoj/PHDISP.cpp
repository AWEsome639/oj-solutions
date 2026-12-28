#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    const long double PI = acosl(-1.0L), TWO = 2*PI;
    int T; if(!(cin>>T)) return 0;
    cout<<fixed<<setprecision(5);
    while(T--){
        long double x,y,eps; cin>>x>>y>>eps;
        long double asx=asinl(x), acy=acosl(y);
        long double u0s[2]={asx, PI-asx};
        long double t0s[2]={acy, -acy};
        long double bestErr=1e100L, bestT=0;
        bool found=false;
        for(int b=0;b<2 && !found;b++){
            long double u0=u0s[b];
            if(u0<0) u0+=TWO;
            long long M=(long long)floorl((1e6L-u0)/TWO);
            if(M<0) M=0;
            for(long long m=0;m<=M;m++){
                long double u=u0+TWO*(long double)m;
                long double t=u*u;
                for(int c=0;c<2;c++){
                    long double z=(t-t0s[c])/TWO;
                    long double err=fabsl(z-roundl(z))*TWO;
                    if(err<bestErr){ bestErr=err; bestT=t; }
                    if(!found && err < eps*0.5L && t < 5e11L){
                        bestErr=err; bestT=t; found=true;
                    }
                }
                if(found) break;
            }
        }
        if(bestT>1e12L) bestT=1e12L;
        cout<<bestT<<"\n";
    }
    return 0;
}
