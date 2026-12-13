#include <bits/stdc++.h>
using namespace std;

int main(){
    int n;
    if(scanf("%d",&n)!=1) return 0;
    vector<int> p(n);
    for(int i=0;i<n;i++) scanf("%d",&p[i]);

    // suffix minimum after position j
    vector<int> suf(n+1);
    suf[n]=INT_MAX;
    for(int i=n-1;i>=0;i--) suf[i]=min(p[i],suf[i+1]);

    // conflict edge: i<j and exists k>j with p[k] < p[i] < p[j]
    vector<vector<int>> g(n);
    for(int i=0;i<n;i++){
        for(int j=i+1;j<n;j++){
            if(p[i]<p[j] && suf[j+1]<p[i]){
                g[i].push_back(j);
                g[j].push_back(i);
            }
        }
    }

    // bipartite coloring; 0 -> S1, 1 -> S2
    vector<int> color(n,-1);
    bool ok=true;
    for(int s=0;s<n && ok;s++){
        if(color[s]!=-1) continue;
        color[s]=0;
        queue<int> q; q.push(s);
        while(!q.empty() && ok){
            int u=q.front(); q.pop();
            for(int v:g[u]){
                if(color[v]==-1){
                    color[v]=1-color[u];
                    q.push(v);
                }else if(color[v]==color[u]){
                    ok=false; break;
                }
            }
        }
    }

    if(!ok){ printf("0\n"); return 0; }

    stack<int> s1,s2;
    vector<char> ops;
    int now=1;
    auto popOnce=[&]()->bool{
        if(!s1.empty() && s1.top()==now){ s1.pop(); ops.push_back('b'); now++; return true; }
        if(!s2.empty() && s2.top()==now){ s2.pop(); ops.push_back('d'); now++; return true; }
        return false;
    };

    for(int i=0;i<n;i++){
        if(color[i]==0){ s1.push(p[i]); ops.push_back('a'); }
        else { s2.push(p[i]); ops.push_back('c'); }
        while(popOnce()){}
    }
    while(!s1.empty() || !s2.empty()){
        if(!popOnce()){ printf("0\n"); return 0; }
    }

    if(now!=n+1){ printf("0\n"); return 0; }
    for(int i=0;i<(int)ops.size();i++){
        printf("%c%c",ops[i], i+1<(int)ops.size()?' ':'\n');
    }
    return 0;
}
