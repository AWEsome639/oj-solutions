#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<int> len(n+1,0), dp(n+1,0), indeg(n+1,0);
    vector<vector<int>> nxt(n+1);
    for(int i=1;i<=n;i++){
        int id,t; if(scanf("%d %d",&id,&t)!=2) return 0;
        len[id]=t;
        while(true){
            int p; if(scanf("%d",&p)!=1) return 0;
            if(p==0)break;
            nxt[p].push_back(id);
            indeg[id]++;
        }
    }
    // 拓扑排序求最长路
    vector<int> q;
    for(int i=1;i<=n;i++){ dp[i]=len[i]; if(indeg[i]==0) q.push_back(i); }
    size_t head=0;
    int ans=0;
    while(head<q.size()){
        int u=q[head++];
        ans=max(ans,dp[u]);
        for(int v:nxt[u]){
            dp[v]=max(dp[v], dp[u]+len[v]);
            if(--indeg[v]==0) q.push_back(v);
        }
    }
    printf("%d\n",ans);
    return 0;
}
