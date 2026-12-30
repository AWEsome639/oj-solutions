#include <cstdio>
typedef unsigned long long ull;
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    static char s[1024], t[1024];
    int K;
    while(T--){
        if(scanf("%1023s %1023s %d",s,t,&K)!=3) break;
        if(K<0) K=0;
        ull mod = 1ULL<<(K>63?63:K);
        if(K>63) mod=(ull)-1;
        ull r=0;
        for(char *p=s; *p; p++){ if(*p>='0'&&*p<='9') r=(r*10+(ull)(*p-'0'))%mod; }
        ull ans;
        if(r==0) ans=mod; else ans = (r & (~r + 1));
        printf("%llu\n", ans);
    }
    return 0;
}
