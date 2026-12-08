#include <cstdio>
static int n,k;static int a[32];static int ans=0;
static bool isp(long long v){if(v<2)return false;for(long long d=2;d*d<=v;d++)if(v%d==0)return false;return true;}
static void dfs(int pos,int cnt,long long sum){if(cnt==k){if(isp(sum))ans++;return;}
 for(int i=pos;i<n;i++){if(n-i<k-cnt)break;dfs(i+1,cnt+1,sum+a[i]);}}
int main(){if(scanf("%d %d",&n,&k)!=2)return 0;for(int i=0;i<n;i++)scanf("%d",&a[i]);dfs(0,0,0);printf("%d\n",ans);return 0;}
