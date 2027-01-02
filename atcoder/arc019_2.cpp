#include <cstdio>
#include <cstring>
static char s[300005];
int main(){
    if(scanf("%s",s)!=1) return 0;
    int n=(int)strlen(s);
    long long total = 25LL*n;
    int mism = 0;
    for(int i=0;i<n/2;i++) if(s[i]!=s[n-1-i]) mism++;
    long long pal = 0;
    if(mism==0) pal = (n%2)? 25 : 0;
    else if(mism==1) pal = 2;
    printf("%lld\n", total-pal);
    return 0;
}
