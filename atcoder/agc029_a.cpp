#include <cstdio>
int main(){
    static char s[200005];
    if(scanf("%s",s)!=1) return 0;
    int n=0; while(s[n]) n++;
    long long ans=0, w=0;
    for(int i=n-1;i>=0;i--){
        if(s[i]=='W') w++;
        else ans += w;
    }
    printf("%lld\n", ans);
    return 0;
}
