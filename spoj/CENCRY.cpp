#include <cstdio>
#include <cstring>
int main(){
    const char *V = "aeiou", *C = "bcdfghjklmnpqrstvwxyz";
    int t; if(scanf("%d",&t)!=1) return 0;
    char s[50005];
    while(t--){
        scanf("%s", s);
        int cntV[26] = {0}, cntC[26] = {0};
        int n = (int)strlen(s);
        for(int i=0;i<n;++i){
            int c = s[i]-'a';
            int k;
            const char *src, *dst; int lsr, ldst, base;
            const char *p = strchr(V, s[i]);
            if(p){ k = ++cntV[c]; src = V; dst = C; lsr = 5; ldst = 21; base = (int)(p - V); }
            else { k = ++cntC[c]; src = C; dst = V; lsr = 21; ldst = 5; base = (int)(strchr(C, s[i]) - C); }
            (void)src; (void)lsr;
            long long pos = (long long)base + (long long)(k-1) * lsr;
            s[i] = dst[pos % ldst];
        }
        puts(s);
    }
    return 0;
}
