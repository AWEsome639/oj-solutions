#include <cstdio>
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    long long P=0, M=0, SP=0;
    for(int k=1;k<=n;k++){
        long long a; if(scanf("%lld",&a)!=1) return 0;
        if(a>M) M=a;
        P+=a;
        long long f=P + (long long)k*M + SP;
        printf("%lld\n",f);
        SP+=P;
    }
    return 0;
}
