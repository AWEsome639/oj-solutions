#include <bits/stdc++.h>
using namespace std;
int N;
char S[5005];
short dp[5005][5005];
int main(){
    scanf("%d",&N); scanf("%s",S);
    int ans=0;
    for(int i=N-1;i>=0;i--) for(int j=N-1;j>i;j--){
        if(S[i]==S[j]) dp[i][j]=1+(i+1<N&&j+1<N?dp[i+1][j+1]:0);
        else dp[i][j]=0;
        int lim=min((int)dp[i][j], j-i);
        if(lim>ans) ans=lim;
    }
    printf("%d\n",ans);
    return 0;
}
