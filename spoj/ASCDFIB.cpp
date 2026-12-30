#include <cstdio>
#include <vector>
int main(){
    const int MOD = 100000;
    static int f[1100005];
    f[1] = 0; f[2] = 1 % MOD;
    for(int i=3;i<=1100000;++i){ int s = f[i-1] + f[i-2]; if(s >= MOD) s -= MOD; f[i] = s; }
    static int cnt[100001];
    int T; if(scanf("%d",&T)!=1) return 0;
    for(int tc=1; tc<=T; ++tc){
        int A,B; scanf("%d %d",&A,&B);
        for(int v=0; v<MOD; ++v) cnt[v] = 0;
        for(int i=A; i<=A+B; ++i) ++cnt[f[i]];
        printf("Case %d:", tc);
        int printed = 0;
        for(int v=0; v<MOD && printed < 100; ++v){
            for(int r=0; r<cnt[v] && printed < 100; ++r){ printf(" %d", v); ++printed; }
        }
        printf("\n");
    }
    return 0;
}
