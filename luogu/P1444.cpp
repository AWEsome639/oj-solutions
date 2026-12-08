#include <cstdio>
#include <vector>
using namespace std;
int n;
long long X[13], Y[13];
int mate[13];
int nxt[13];
int ans=0;
bool loopStrict(){
    for(int s=0;s<n;s++){
        vector<char> vis(n,0);
        int cur=s;
        while(cur!=-1 && !vis[cur]){
            vis[cur]=1;
            int out=mate[cur];
            cur=nxt[out];
        }
        if(cur!=-1) return true;   // 重复访问 ⇒ 环
    }
    return false;
}
void dfs(int idx){
    while(idx<n && mate[idx]!=-1) idx++;
    if(idx==n){
        if(loopStrict()) ans++;
        return;
    }
    for(int j=idx+1;j<n;j++){
        if(mate[j]!=-1) continue;
        mate[idx]=j; mate[j]=idx;
        dfs(idx+1);
        mate[idx]=-1; mate[j]=-1;
    }
}
int main(){
    if(scanf("%d",&n)!=1)return 0;
    for(int i=0;i<n;i++){ if(scanf("%lld %lld",&X[i],&Y[i])!=2) return 0; mate[i]=-1; }
    // nxt[i]：同 y、x 更大的最近虫洞
    for(int i=0;i<n;i++){
        nxt[i]=-1;
        for(int j=0;j<n;j++){
            if(j==i) continue;
            if(Y[j]==Y[i] && X[j]>X[i]){
                if(nxt[i]==-1 || X[j]<X[nxt[i]]) nxt[i]=j;
            }
        }
    }
    dfs(0);
    printf("%d\n", ans);
    return 0;
}
