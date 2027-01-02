#include <cstdio>
int main(){int n,s;scanf("%d %d",&n,&s);static char dp[10005];dp[0]=1;for(int i=0;i<n;i++){int a;scanf("%d",&a);for(int v=s;v>=a;v--)if(dp[v-a])dp[v]=1;}printf(dp[s]?"Yes\n":"No\n");return 0;}
