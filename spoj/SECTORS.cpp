#include <cstdio>
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N; scanf("%d",&N);
        long long so=0, se=0;
        for(int i=0;i<N;i++){ long long x; scanf("%lld",&x); if(i%2) se+=x; else so+=x; }
        if(N%2) printf("YES\n");
        else printf("%s\n", so==se?"YES":"NO");
    }
    return 0;
}
