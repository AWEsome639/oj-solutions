#include <cstdio>
#include <cstring>
static int N,K;static int a[16],best[16];static int bestMax=-1;
static int dp[100005];
static int compute(int cur){int maxCoin=a[cur-1]*N;for(int i=0;i<=maxCoin;i++)dp[i]=1e9;dp[0]=0;
 for(int i=1;i<=maxCoin;i++){for(int j=0;j<cur;j++)if(a[j]<=i&&dp[i-a[j]]+1<dp[i])dp[i]=dp[i-a[j]]+1;}
 for(int i=1;i<=maxCoin;i++)if(dp[i]>N)return i-1;return maxCoin;}
static void dfs(int cur,int cover){if(cur==K){if(cover>bestMax){bestMax=cover;for(int i=0;i<K;i++)best[i]=a[i];}return;}
 for(int v=a[cur-1]+1;v<=cover+1;v++){a[cur]=v;int nc=compute(cur+1);dfs(cur+1,nc);}}
int main(){if(scanf("%d %d",&N,&K)!=2)return 0;a[0]=1;int c=compute(1);dfs(1,c);
for(int i=0;i<K;i++)printf("%d%c",best[i],i<K-1?' ':'\n');printf("MAX=%d\n",bestMax);return 0;}
