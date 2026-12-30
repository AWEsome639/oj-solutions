#include <cstdio>
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    long long mousho=0, manatsu=0, natsu=0, nettai=0, fuyu=0, mafuyu=0;
    for(int i=0;i<n;i++){
        double mt, lt; scanf("%lf %lf",&mt,&lt);
        long long hi = (long long)(mt*10 + (mt>=0?0.5:-0.5));
        long long lo = (long long)(lt*10 + (lt>=0?0.5:-0.5));
        if(hi>=350) mousho++;
        else if(hi>=300) manatsu++;
        else if(hi>=250) natsu++;
        if(lo>=250) nettai++;
        if(lo<0 && hi>=0) fuyu++;
        if(hi<0) mafuyu++;
    }
    printf("%lld %lld %lld %lld %lld %lld\n", mousho, manatsu, natsu, nettai, fuyu, mafuyu);
    return 0;
}
