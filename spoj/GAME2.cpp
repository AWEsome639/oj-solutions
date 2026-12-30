#include <cstdio>
static int a[300005];
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N; scanf("%d",&N);
        int M=0;
        for(int i=0;i<N;i++){ scanf("%d",&a[i]); if(a[i]>M) M=a[i]; }
        if(M==0){ printf("0\n"); continue; }
        long long c=0;
        for(int i=0;i<N;i++) if(a[i]==M) c++;
        if(c%2==0){ printf("0\n"); continue; }
        if(c>=3){ printf("%lld\n", c*(long long)M); continue; }
        int S=0;
        for(int i=0;i<N;i++) if(a[i]<M && a[i]>S) S=a[i];
        if(S==0){ printf("1\n"); continue; }
        long long sc=0;
        for(int i=0;i<N;i++) if(a[i]==S) sc++;
        long long ans = (sc%2==0) ? (long long)S : 1;
        printf("%lld\n", ans);
    }
    return 0;
}
