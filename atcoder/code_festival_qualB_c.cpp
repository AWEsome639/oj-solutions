#include <cstdio>
#include <cstring>
static char s1[100005], s2[100005], s3[100005];
int main(){
    if(scanf("%s",s1)!=1) return 0;
    if(scanf("%s",s2)!=1) return 0;
    if(scanf("%s",s3)!=1) return 0;
    int len=(int)strlen(s1); int N=len/2;
    long long c1[26]={0},c2[26]={0},c3[26]={0};
    for(int i=0;i<len;i++){ c1[s1[i]-'A']++; c2[s2[i]-'A']++; c3[s3[i]-'A']++; }
    long long need=0, cap=0;
    for(int c=0;c<26;c++){
        long long y = c3[c]-c1[c]; if(y<0) y=0;
        if(y>c2[c]){ printf("NO\n"); return 0; }
        if(c3[c]-y > c1[c]){ printf("NO\n"); return 0; }
        need += y;
        long long mx = c2[c]<c3[c]? c2[c]:c3[c];
        cap += mx - y;
    }
    if(need > N || need + cap < N) printf("NO\n"); else printf("YES\n");
    return 0;
}
