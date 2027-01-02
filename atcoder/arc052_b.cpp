#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,Q; if(scanf("%d %d",&N,&Q)!=2) return 0;
    vector<long double> X(N),R(N),H(N);
    for(int i=0;i<N;i++){ double x,r,h; scanf("%lf %lf %lf",&x,&r,&h); X[i]=x;R[i]=r;H[i]=h; }
    const long double PI=acosl(-1.0L);
    vector<long double> coef(N), apex(N);
    for(int i=0;i<N;i++){ coef[i]=PI*R[i]*R[i]/(3.0L*H[i]*H[i]); apex[i]=X[i]+H[i]; }
    string out;
    char buf[64];
    for(int k=0;k<Q;k++){
        long long A,B; scanf("%lld %lld",&A,&B);
        long double tot=0;
        for(int i=0;i<N;i++){
            long double a=max((long double)A, X[i]);
            long double b=min((long double)B, apex[i]);
            if(a>=b) continue;
            long double da=apex[i]-a, db=apex[i]-b;
            tot += coef[i]*(da*da*da - db*db*db);
        }
        snprintf(buf,sizeof(buf),"%.6Lf",tot);
        out+=buf; out+='\n';
    }
    fputs(out.c_str(), stdout);
    return 0;
}
