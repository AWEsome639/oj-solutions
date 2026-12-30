#include <cstdio>
static int a[505][505];
static int R,C,A,B;

static int feasible(long long x){
    static long long col[505];
    for(int j=0;j<C;j++) col[j]=0;
    int strips=0;
    for(int i=0;i<R;i++){
        for(int j=0;j<C;j++) col[j]+=a[i][j];
        int pieces=0;
        long long acc=0;
        for(int j=0;j<C;j++){
            acc+=col[j];
            if(acc>=x){pieces++;acc=0;}
        }
        if(pieces>=B){
            strips++;
            for(int j=0;j<C;j++) col[j]=0;
        }
    }
    return strips>=A;
}

int main(){
    if(scanf("%d %d %d %d",&R,&C,&A,&B)!=4) return 0;
    for(int i=0;i<R;i++) for(int j=0;j<C;j++) scanf("%d",&a[i][j]);
    long long lo=0, hi=4000000000LL;
    while(lo<hi){
        long long mid=(lo+hi+1)/2;
        if(feasible(mid)) lo=mid; else hi=mid-1;
    }
    printf("%lld\n", lo);
    return 0;
}
