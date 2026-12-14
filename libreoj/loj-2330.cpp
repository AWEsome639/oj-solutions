#include <bits/stdc++.h>
using namespace std;

int W,T,n;
vector<vector<int>> g;
vector<int> sz, f, dep, son1, son2, ans;

int cmp(int x,int y){ return sz[x]>sz[y]?x:y; }

void dfs1(int x,int fa){
    sz[x]=1; dep[x]=dep[fa]+1;
    son1[x]=son2[x]=0;
    for(int y:g[x]){
        if(y==fa) continue;
        dfs1(y,x);
        sz[x]+=sz[y];
        if(sz[y]>sz[son1[x]]){ son2[x]=son1[x]; son1[x]=y; }
        else if(sz[y]>sz[son2[x]]) son2[x]=y;
    }
    int h=son1[x];
    if(sz[h]-2*f[h] <= sz[x]-sz[h]-1) f[x]=(sz[x]-1)/2;
    else f[x]=sz[x]-1-sz[h]+f[h];
}

void dfs2(int x,int fa,int t){
    int k=cmp(t,son1[x]);
    if(sz[k]-2*f[k] <= n-dep[x]-sz[k])
        ans[x]=((n&1)==(dep[x]&1));
    for(int y:g[x]){
        if(y==fa) continue;
        int out = (y==son1[x]) ? cmp(son2[x],t) : cmp(son1[x],t);
        dfs2(y,x,out);
    }
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> W >> T;
    while(T--){
        cin >> n;
        g.assign(n+1,{});
        for(int i=1;i<n;i++){
            int a,b; cin >> a >> b;
            g[a].push_back(b); g[b].push_back(a);
        }
        sz.assign(n+1,0); f.assign(n+1,0); dep.assign(n+1,0);
        son1.assign(n+1,0); son2.assign(n+1,0); ans.assign(n+1,0);
        dfs1(1,0);
        dfs2(1,0,0);
        if(W==3) cout << ans[1] << "\n";
        else {
            for(int i=1;i<=n;i++) cout << ans[i];
            cout << "\n";
        }
    }
    return 0;
}
// Time: O(n), Memory: O(n)
