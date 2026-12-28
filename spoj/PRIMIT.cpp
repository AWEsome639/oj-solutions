#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin>>T)) return 0;
    while(T--){
        int n; cin>>n;
        const int MAXV=1000;
        vector<int> outdeg(MAXV+1,0), indeg(MAXV+1,0), par(MAXV+1);
        vector<char> used(MAXV+1,0);
        for(int i=0;i<=MAXV;i++) par[i]=i;
        function<int(int)> find=[&](int x)->int{
            while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; }
            return x;
        };
        auto unite=[&](int a,int b){
            a=find(a); b=find(b);
            if(a!=b) par[a]=b;
        };
        for(int i=0;i<n;i++){
            int l,r; cin>>l>>r;
            outdeg[l]++; indeg[r]++;
            used[l]=used[r]=1;
            unite(l,r);
        }
        vector<int> pos(MAXV+1,0);
        vector<char> rootUsed(MAXV+1,0);
        for(int v=1;v<=MAXV;v++){
            if(!used[v]) continue;
            int rt=find(v);
            rootUsed[rt]=1;
            int d=outdeg[v]-indeg[v];
            if(d>0) pos[rt]+=d;
        }
        long long trails=0;
        for(int v=1;v<=MAXV;v++) if(rootUsed[v]) trails += max(1,pos[v]);
        cout << (long long)n + trails << "\n";
    }
    return 0;
}
