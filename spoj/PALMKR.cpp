#include <cstdio>
#include <cstring>
#include <string>
using namespace std;
static char s[105];
static int dp[105][105];
static string build(int i,int j){
    if(i>j) return string();
    if(i==j) return string(1,s[i]);
    if(s[i]==s[j]){ char c=s[i]; return c + build(i+1,j-1) + c; }
    bool ca = (dp[i+1][j]+1 == dp[i][j]);
    bool cb = (dp[i][j-1]+1 == dp[i][j]);
    if(ca && cb){
        if(s[i]<=s[j]){ char c=s[i]; return c + build(i+1,j) + c; }
        else { char c=s[j]; return c + build(i,j-1) + c; }
    }
    if(ca){ char c=s[i]; return c + build(i+1,j) + c; }
    char c=s[j]; return c + build(i,j-1) + c;
}
int main(){int T; if(scanf("%d",&T)!=1) return 0; for(int tc=1;tc<=T;tc++){
    scanf("%s", s); int n=(int)strlen(s);
    for(int i=0;i<n;i++) dp[i][i]=0;
    for(int len=2;len<=n;len++) for(int i=0;i+len-1<n;i++){int j=i+len-1;
        if(s[i]==s[j]) dp[i][j]=dp[i+1][j-1];
        else { int a=dp[i+1][j]+1, b=dp[i][j-1]+1; dp[i][j]= a<b?a:b; } }
    string pal = build(0,n-1);
    printf("Case %d: %d %s\n", tc, dp[0][n-1], pal.c_str()); }
    return 0;}
