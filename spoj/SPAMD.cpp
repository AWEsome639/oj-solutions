#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 2000005;
static int Sp[MAXN+2], Sn[MAXN+2];

static char ibuf[1<<16];
static size_t ipos, ilen;
static inline int gc(){
    if(ipos==ilen){ ilen=fread(ibuf,1,sizeof(ibuf),stdin); ipos=0; if(!ilen) return -1; }
    return ibuf[ipos++];
}
static bool readInt(long long &x){
    int c=gc(); while(c!=-1 && (c<'0'||c>'9')) c=gc();
    if(c==-1) return false;
    x=0; while(c>='0'&&c<='9'){ x=x*10+(c-'0'); c=gc(); }
    return true;
}

int main(){
    long long N, a0, A, B, M;
    static int trans[16];
    while(readInt(N)){
        if(!readInt(a0)||!readInt(A)||!readInt(B)||!readInt(M)) return 0;
        const int m = (int)M;
        for(int v=0; v<m; v++) trans[v] = (int)((A*v + B) % M);
        int a = (int)a0;
        long long ts = 0;
        Sp[0]=0; Sn[0]=0;
        for(long long k=0;k<=N;k++){
            int pos = a;
            a = trans[a];
            int neg = a;
            a = trans[a];
            ts += pos;
            Sp[k+1] = Sp[k] + pos;
            Sn[k+1] = Sn[k] + neg;
        }
        if(ts == 0){ printf("1.000000\n"); continue; }
        const double tsf = (double)ts;
        double lam = 0.0;
        for(int iter=0; iter<30; iter++){
            const double c1 = 2.0-lam, c2 = -lam;
            double minW = 0.0, bestExc = -1e300, bestTP = 0.0, bestFP = 0.0;
            long long amin = 0;
            const int *ps = Sp, *ns = Sn;
            for(long long b=1;b<=N+1;b++){
                double w = c1*(double)ps[b] + c2*(double)ns[b];
                double exc = w - minW;
                if(exc > bestExc){
                    bestExc = exc;
                    bestTP = (double)(ps[b]-ps[amin]);
                    bestFP = (double)(ns[b]-ns[amin]);
                }
                if(w < minW){ minW = w; amin = b; }
            }
            double denom = bestTP + bestFP + tsf;
            double nl = (denom > 0.0) ? 2.0*bestTP/denom : 0.0;
            if(nl < 0.0) nl = 0.0;
            if(nl > 1.0) nl = 1.0;
            if(fabs(nl-lam) < 1e-12){ lam = nl; break; }
            lam = nl;
        }
        printf("%.6f\n", lam);
    }
    return 0;
}
