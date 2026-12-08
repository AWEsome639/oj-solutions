#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    static char s[100005];
    if(scanf("%s",s)!=1)return 0;
    int n=strlen(s);
    // 最少插入数 = n - 最长回文子序列长度 = n - LCS(s, reverse(s))
    vector<int> pre(n+1,0), cur(n+1,0);
    for(int i=1;i<=n;i++){
        cur[0]=0;
        for(int j=1;j<=n;j++){
            if(s[i-1]==s[n-j]) cur[j]=pre[j-1]+1;
            else cur[j]=max(pre[j], cur[j-1]);
        }
        pre=cur;
    }
    printf("%d\n", n-(int)pre[n]);
    return 0;
}
