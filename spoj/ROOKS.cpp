#include <cstdio>
#include <climits>
#include <algorithm>
using namespace std;
static int a[305][305];
static long long rs[305], cs[305];
static const long long NEG = -(1LL<<60);
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++){ scanf("%d",&a[i][j]); rs[i]+=a[i][j]; cs[j]+=a[i][j]; }
    long long best=NEG;
    for(int r1=1;r1<=n;r1++) for(int r2=r1+1;r2<=n;r2++){
        long long f1=NEG,f2=NEG,g1=NEG,g2=NEG; int fi1=-1,fi2=-1,gi1=-1,gi2=-1;
        for(int c=1;c<=n;c++){
            long long f=cs[c]-2LL*a[r1][c]-a[r2][c];
            long long g=cs[c]-a[r1][c]-2LL*a[r2][c];
            if(f>f1){ f2=f1; fi2=fi1; f1=f; fi1=c; } else if(f>f2){ f2=f; fi2=c; }
            if(g>g1){ g2=g1; gi2=gi1; g1=g; gi1=c; } else if(g>g2){ g2=g; gi2=c; }
        }
        long long base = rs[r1]+rs[r2];
        if(fi1>0 && gi1>0 && fi1!=gi1) best=max(best, base+f1+g1);
        if(fi1>0 && gi2>0 && fi1!=gi2) best=max(best, base+f1+g2);
        if(fi2>0 && gi1>0 && fi2!=gi1) best=max(best, base+f2+g1);
        if(fi2>0 && gi2>0 && fi2!=gi2) best=max(best, base+f2+g2);
        for(int c=1;c<=n;c++){
            best=max(best, rs[r1]+rs[r2]+cs[c]-2LL*a[r1][c]-2LL*a[r2][c]);
        }
    }
    for(int r=1;r<=n;r++){
        long long b1=NEG,b2=NEG; int i1=-1,i2=-1;
        for(int c=1;c<=n;c++){
            long long v = cs[c]-2LL*a[r][c];
            if(v>b1){ b2=b1; i2=i1; b1=v; i1=c; } else if(v>b2){ b2=v; i2=c; }
        }
        if(i1>0 && i2>0) best=max(best, rs[r]+b1+b2);
    }
    printf("%lld\n", best);
    return 0;
}
