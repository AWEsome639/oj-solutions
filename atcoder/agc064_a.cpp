#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; 
    if(!(cin>>N)) return 0;
    if(N==3){ printf("1 3 2 3 2 3\n"); return 0; }
    vector<long long> x(N+1,0);
    long long a_sel=-1;
    for(long long a=2;a<=N*1LL;a++){
        for(int i=0;i<=N;i++) x[i]=0;
        x[N-1]=2LL*N-a;
        if(N-2>=1){ if(a-2<0) continue; x[N-2]=a-2; }
        bool ok=true;
        for(int m=N-3;m>=1;m--){
            long long v=m+1;
            long long zv=(v==N-2?a:0);
            long long zvm2=(v==N?a:0);
            x[m]=2*v-x[m+1]-zvm2-zv;
            if(x[m]<0){ ok=false; break; }
        }
        if(!ok) continue;
        if(x[1]!=2) continue;
        bool good=true;
        for(int v=1;v<=N;v++){
            long long zz=(v==N-2?a:0)+(v==N?a:0);
            long long s=(v>=2?x[v-1]:0)+(v<=N-1?x[v]:0)+zz;
            if(s!=2LL*v){ good=false; break; }
        }
        if(!good) continue;
        // connectivity over nonzero edges
        vector<vector<int>> g(N+1);
        for(int i=1;i<=N-1;i++) if(x[i]>0){ g[i].push_back(i+1); g[i+1].push_back(i); }
        if(a>0){ g[N-2].push_back(N); g[N].push_back(N-2); }
        vector<int> seen(N+1,0); vector<int> st; st.push_back(1); seen[1]=1; int cnt=0;
        while(!st.empty()){ int u=st.back(); st.pop_back(); cnt++; for(int w:g[u]) if(!seen[w]){ seen[w]=1; st.push_back(w);} }
        if(cnt!=N) continue;
        a_sel=a; break;
    }
    if(a_sel<0) return 1;
    // build edges
    vector<int> eu,ev;
    for(int i=1;i<=N-1;i++) for(long long t=0;t<x[i];t++){ eu.push_back(i); ev.push_back(i+1); }
    for(long long t=0;t<a_sel;t++){ eu.push_back(N-2); ev.push_back(N); }
    int M=eu.size();
    vector<vector<int>> adj(N+1);
    for(int i=0;i<M;i++){ adj[eu[i]].push_back(i); adj[ev[i]].push_back(i); }
    vector<char> used(M,0);
    vector<int> ptr(N+1,0), stack_, res;
    stack_.push_back(1);
    while(!stack_.empty()){
        int v=stack_.back();
        while(ptr[v]<(int)adj[v].size() && used[adj[v][ptr[v]]]) ptr[v]++;
        if(ptr[v]==(int)adj[v].size()){ res.push_back(v); stack_.pop_back(); }
        else{
            int eid=adj[v][ptr[v]];
            used[eid]=1;
            int w=(eu[eid]==v?ev[eid]:eu[eid]);
            stack_.push_back(w);
        }
    }
    reverse(res.begin(),res.end());
    // res has M+1 vertices, last == first
    string out;
    for(int i=0;i<M;i++){ out+=to_string(res[i]); if(i+1<M) out+=' '; }
    printf("%s\n", out.c_str());
    return 0;
}
