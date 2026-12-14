#include <bits/stdc++.h>
using namespace std;
int N,M,K;
vector<vector<int>> adj;
vector<int> col;
long long ans=0;

void dfs(int u,int depth,int mask){
    for(int v:adj[u]){
        int c=1<<col[v];
        if(mask&c) continue;
        ans++;
        if(depth+1<K) dfs(v,depth+1,mask|c);
    }
}

int main(){
    scanf("%d%d%d",&N,&M,&K);
    adj.assign(N+1,{});
    col.assign(N+1,0);
    for(int i=1;i<=N;i++){scanf("%d",&col[i]);col[i]--;}
    for(int i=0;i<M;i++){int a,b;scanf("%d%d",&a,&b);adj[a].push_back(b);adj[b].push_back(a);}
    for(int s=1;s<=N;s++){
        dfs(s,1,1<<col[s]);
    }
    printf("%lld\n",ans);
    return 0;
}
// Time: O(N K * branch), Memory: O(N+M)
