#include <cstdio>
static int st[7][300005];
static int tp[7];
int main(){
    int N,P;
    if(scanf("%d %d",&N,&P)!=2) return 0;
    long long moves=0;
    for(int i=0;i<N;i++){
        int s,f;
        scanf("%d %d",&s,&f);
        while(tp[s]>0 && st[s][tp[s]-1] > f){ tp[s]--; moves++; }
        if(tp[s]==0 || st[s][tp[s]-1] != f){ st[s][tp[s]++]=f; moves++; }
    }
    printf("%lld\n", moves);
    return 0;
}
